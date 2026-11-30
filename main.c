#include <stdio.h>
#include <stdlib.h>
#include "wav.h"
#include "synth.h"
#include "dsp.h"

int main() {
    int duration_sec = 3;
    int total_samples = SAMPLE_RATE * duration_sec;

    int16_t *buffer = (int16_t *)malloc(total_samples * sizeof(int16_t));
    if (!buffer) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }
    ADSREnvelope my_adsr = {
        .attack = 0.5f,
        .decay = 0.2f,
        .sustain = 0.7f,
        .release = 1.0f
    };
    generate_wave(buffer, total_samples, 440.0, WAVE_SQUARE, 0.8f, my_adsr);
    DelayEffect my_delay;
    delay_init(&my_delay, 0.3f, 0.5f, 0.6f, SAMPLE_RATE);
    delay_process(&my_delay, buffer, total_samples);

    save_wav("echo_note.wav", buffer, total_samples);
    delay_free(&my_delay);
    free(buffer);

    printf("Готово! Файл 'echo_note.wav' сохранен.\n");
    return 0;
}