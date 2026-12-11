#ifndef MIXER_H
#define MIXER_H

#include <stdint.h>

// Функция смешивает два аудио буфера вместе в целевой буфер
void mix_buffers(int16_t *dest, const int16_t *src1, const int16_t *src2, int num_samples, float mix1, float mix2);

#endif