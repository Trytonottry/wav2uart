#include "wav.h"
#include <stdlib.h>
#include <string.h>

static uint32_t read_u32le(const uint8_t *p) {
    return p[0] | (p[1]<<8) | (p[2]<<16) | (p[3]<<24);
}
static uint16_t read_u16le(const uint8_t *p) {
    return p[0] | (p[1]<<8);
}

int wav_load(const char *path, wav_t *out) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return -1;

    uint8_t hdr[44];
    if (fread(hdr, 1, 44, fp) != 44) goto fail;

    if (memcmp(hdr,    "RIFF", 4) != 0) goto fail;
    if (memcmp(hdr+8,  "WAVE", 4) != 0) goto fail;
    if (memcmp(hdr+12, "fmt ", 4) != 0) goto fail;

    uint16_t fmt = read_u16le(hdr+20);
    if (fmt != 1) goto fail;              /* PCM only */

    out->num_channels   = read_u16le(hdr+22);
    out->sample_rate    = read_u32le(hdr+24);
    out->bits_per_sample= read_u16le(hdr+34);
    if (out->bits_per_sample != 16) goto fail;

    /* ищем data-чанк */
    uint32_t data_ofs = 12 + 8 + read_u32le(hdr+16);
    fseek(fp, data_ofs, SEEK_SET);
    uint8_t chunk_id[4];
    uint32_t chunk_size;
    while (1) {
        if (fread(chunk_id, 1, 4, fp) != 4) goto fail;
        if (fread(&chunk_size, 1, 4, fp) != 4) goto fail;
        chunk_size = read_u32le((uint8_t*)&chunk_size);
        if (memcmp(chunk_id, "data", 4) == 0) {
            out->data_size = chunk_size;
            break;
        }
        fseek(fp, chunk_size, SEEK_CUR);
    }

    out->data = malloc(out->data_size);
    if (!out->data) goto fail;
    if (fread(out->data, 1, out->data_size, fp) != out->data_size) goto fail2;

    fclose(fp);
    return 0;

fail2:
    free(out->data);
fail:
    fclose(fp);
    return -1;
}

void wav_free(wav_t *w) {
    if (w && w->data) free(w->data);
}

int16_t wav_get_sample(const wav_t *w, uint32_t idx) {
    uint32_t stride = (w->bits_per_sample/8) * w->num_channels;
    uint8_t *p = w->data + idx * stride;
    return (int16_t)(p[0] | (p[1]<<8));
}

uint32_t wav_sample_count(const wav_t *w) {
    return w->data_size / ((w->bits_per_sample/8) * w->num_channels);
}