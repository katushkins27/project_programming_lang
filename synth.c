#include "synth.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void generate_wave(int16_t *buffer, int num_samples, double frequency, WaveType type, float volume, ADSREnvelope adsr) {
    float total_duration = (float)num_samples / 44100.0;
    for (int i = 0; i < num_samples; i++) {
        double t = (double)i / 44100.0;
        double value = 0.0;

        switch (type) {
            case WAVE_SINE:
                value = sin(2.0 * M_PI * frequency * t);
                break;
                
            case WAVE_SQUARE:
                // Квадратная волна
                // если синус > 0, то 1, иначе -1
                value = sin(2.0 * M_PI * frequency * t) >= 0 ? 1.0 : -1.0;
                break;
                
            case WAVE_SAW: {
                // Пилообразная волна
                double period = 1.0 / frequency;
                double t_mod = fmod(t, period);
                value = 2.0 * (t_mod / period) - 1.0;
                break;
            }
        }

        // Считаем коэффициент ADSR
        float envelope = 0.0f;
        float release_start = total_duration - adsr.release;
        if (release_start < adsr.attack) release_start = adsr.attack;
        // Нарастание
        if (t < adsr.attack && adsr.attack > 0.0f) {
            envelope = (float)(t / adsr.attack);
        // Спад и удержание
        } else if (t < release_start) {
            float time_in_decay = (float)(t - adsr.attack);
            if (adsr.decay > 0.0f && time_in_decay < adsr.decay) {
                float progress = time_in_decay / adsr.decay;
                envelope = 1.0f - (1.0f - adsr.sustain) * progress;
            } else {
                envelope = adsr.sustain;
            }
        }
        // Затухание в конце
        else {
            float time_in_release = (float)(t - release_start);
            float rel_duration = total_duration - release_start;
            if (rel_duration > 0.0f) {
                float progress = time_in_release / rel_duration;
                envelope = adsr.sustain * (1.0f - progress);
                if (envelope < 0.0f) envelope = 0.0f;
            } else {
                envelope = 0.0f;
            }
        }

        buffer[i] = (int16_t)(value * volume * envelope * 10000.0);
    }
}