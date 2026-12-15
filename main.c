#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "wav.h"
#include "synth.h"
#include "dsp.h"
#include "parser.h"
#include "mixer.h"

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // Включаем UTF-8 для русского языка в консоли
    #endif
    SongScore score = parse_score_file("song.txt");
    if (score.count == 0) {
        printf("Партитура пуста или файл не найден!\n");
        return 1;
    }
    printf("Успешно загружено нот из файла: %d (Темп: %d BPM)\n", score.count, score.default_tempo);

    float tempo_scale = 140.0f / (float)score.default_tempo;
    int total_samples = 0;
    for (int i = 0; i < score.count; i++) {
        total_samples += (int)(score.notes[i].duration * tempo_scale * SAMPLE_RATE);
    }

    int16_t *lead_buffer = (int16_t *)calloc(total_samples, sizeof(int16_t));
    int16_t *bass_buffer = (int16_t *)calloc(total_samples, sizeof(int16_t));
    int16_t *final_mix   = (int16_t *)calloc(total_samples, sizeof(int16_t));

    if (!lead_buffer || !bass_buffer || !final_mix) {
        printf("Ошибка выделения памяти!\n");
        free_score(&score);
        return 1;
    }

    ADSREnvelope bell_lead = { .attack = 0.006f, .decay = 0.18f, .sustain = 0.25f, .release = 0.10f };
    ADSREnvelope soft_bass = { .attack = 0.015f, .decay = 0.25f, .sustain = 0.20f, .release = 0.15f };

    // Ведущая дорожка
    int current_sample_offset = 0;
    for (int i = 0; i < score.count; i++) {
        int note_samples = (int)(score.notes[i].duration * tempo_scale * SAMPLE_RATE);
        
        if (!score.notes[i].is_rest) {
            int16_t *note_buffer = (int16_t *)malloc(note_samples * sizeof(int16_t));
            if (note_buffer) {
                generate_wave(note_buffer, note_samples, score.notes[i].frequency, score.notes[i].wave_type, 0.75f, bell_lead);
                for (int j = 0; j < note_samples; j++) {
                    lead_buffer[current_sample_offset + j] = note_buffer[j];
                }
                free(note_buffer);
            }
        }
        current_sample_offset += note_samples;
    }
    // Бас дорожка
    current_sample_offset = 0;
    for (int i = 0; i < score.count; i++) {
        int note_samples = (int)(score.notes[i].duration * tempo_scale * SAMPLE_RATE);
        
        if (!score.notes[i].is_rest && score.notes[i].frequency > 0.0) {
            int16_t *note_buffer = (int16_t *)malloc(note_samples * sizeof(int16_t));
            if (note_buffer) {
                generate_wave(note_buffer, note_samples, score.notes[i].frequency / 2.0, score.notes[i].wave_type, 0.30f, soft_bass);
                for (int j = 0; j < note_samples; j++) {
                    bass_buffer[current_sample_offset + j] = note_buffer[j];
                }
                free(note_buffer);
            }
        }
        current_sample_offset += note_samples;
    }
    // Микшер
    mix_buffers(final_mix, lead_buffer, bass_buffer, total_samples, 0.80f, 0.20f);
    // Пайплайн DSP
    DelayEffect my_delay;
    delay_init(&my_delay, 0.2f, 0.25f, 0.35f, SAMPLE_RATE);
    delay_process(&my_delay, final_mix, total_samples);
    delay_free(&my_delay);

    LowPassFilter lpf;
    lowpass_init(&lpf, 3500.0f, SAMPLE_RATE);
    lowpass_process(&lpf, final_mix, total_samples);
    // Экспорт в WAV
    save_wav("full_song.wav", final_mix, total_samples);

    free(lead_buffer);
    free(bass_buffer);
    free(final_mix);
    free_score(&score);

    printf("Готово! Файл 'full_song.wav' сохранен.\n");
    return 0;
}