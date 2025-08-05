#include "../include/wav.h"
#include <stdio.h>
#include <assert.h>

int main() {
    wav_t w;
    assert(wav_load("sample.wav", &w) == 0);
    printf("Samples: %u\n", wav_sample_count(&w));
    wav_free(&w);
    return 0;
}