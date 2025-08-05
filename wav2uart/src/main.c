#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "wav.h"
#include "uart.h"

static void usage(const char *name) {
    printf("Usage: %s <file.wav> <tty> <baud>\n", name);
}

int main(int argc, char **argv) {
    if (argc != 4) { usage(argv[0]); return 1; }

    wav_t w = {0};
    if (wav_load(argv[1], &w) < 0) {
        fprintf(stderr, "Cannot load WAV\n");
        return 1;
    }

    int fd = uart_open(argv[2], atoi(argv[3]));
    if (fd < 0) {
        perror("uart_open");
        wav_free(&w);
        return 1;
    }

    const uint32_t threshold = 500;           /* регулируйте по громкости */
    const uint32_t delay_us  = 1000000 / w.sample_rate;

    for (uint32_t i = 0; i < wav_sample_count(&w); ++i) {
        int16_t s = wav_get_sample(&w, i);
        uint8_t bit = (abs(s) > threshold) ? '1' : '0';
        if (uart_send(fd, bit) < 0) {
            perror("uart_send");
            break;
        }
        usleep(delay_us);
    }

    uart_close(fd);
    wav_free(&w);
    return 0;
}