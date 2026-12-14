#ifndef DSP_H
#define DSP_H

#include <stdint.h>

// Для эффекта эха
typedef struct {
    float *delay_buffer;
    int buffer_size;
    int write_index;
    float feedback;
    float mix;
} DelayEffect;

void delay_init(DelayEffect *delay, float delay_seconds, float feedback, float mix, int sample_rate);
void delay_process(DelayEffect *delay, int16_t *buffer, int num_samples);
// Освобождение памяти
void delay_free(DelayEffect *delay);

// Фильтр низких частот
typedef struct {
    float alpha;
    float prev_output;
} LowPassFilter;

void lowpass_init(LowPassFilter *filter, float cutoff_hz, int sample_rate);
void lowpass_process(LowPassFilter *filter, int16_t *buffer, int num_samples);

#endif