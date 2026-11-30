#include "dsp.h"
#include <stdlib.h>
#include <string.h>

void delay_init(DelayEffect *delay, float delay_seconds, float feedback, float mix, int sample_rate) {
    delay->buffer_size = (int)(delay_seconds * sample_rate);
    delay->delay_buffer = (float *)calloc(delay->buffer_size, sizeof(float)); // Выделяем и зануляем память
    delay->write_index = 0;
    delay->feedback = feedback;
    delay->mix = mix;
}

void delay_process(DelayEffect *delay, int16_t *buffer, int num_samples) {
    if (!delay->delay_buffer || delay->buffer_size <= 0) return;

    for (int i = 0; i < num_samples; i++) {
        float input = (float)buffer[i];
        // Читаем задержанный звук из кольцевого буфера
        float delayed = delay->delay_buffer[delay->write_index];
        float output = input + delayed * delay->mix;
        delay->delay_buffer[delay->write_index] = input + delayed * delay->feedback;
        delay->write_index = (delay->write_index + 1) % delay->buffer_size;
        if (output > 32767.0f) output = 32767.0f;
        if (output < -32768.0f) output = -32768.0f;

        buffer[i] = (int16_t)output;
    }
}

void delay_free(DelayEffect *delay) {
    if (delay->delay_buffer) {
        free(delay->delay_buffer);
        delay->delay_buffer = NULL;
    }
}