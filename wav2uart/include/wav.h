#ifndef WAV_H
#define WAV_H

#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t sample_rate;
    uint16_t bits_per_sample;
    uint16_t num_channels;
    uint32_t data_size;      /* размер блока данных */
    uint8_t  *data;          /* сырые сэмплы (little-endian) */
} wav_t;

/* Загружает весь WAV-файл в память.
   Возвращает 0 при успехе, -1 при ошибке. */
int  wav_load(const char *path, wav_t *out);

/* Освобождает память */
void wav_free(wav_t *w);

/* Возвращает i-й 16-битный моно-отсчёт */
int16_t wav_get_sample(const wav_t *w, uint32_t idx);

/* Количество отсчётов (моно) */
uint32_t wav_sample_count(const wav_t *w);

#endif