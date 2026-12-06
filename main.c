#include <stdio.h>
#include <stdlib.h>
#include "wav.h"
#include "synth.h"
#include "dsp.h"
#include "parser.h"

int main() {

    SongScore score = parse_score_file("song.txt");
    if (score.count == 0) {
        printf("Партитура пуста или файл не найден!\n");
        return 1;
    }
    printf("Успешно загружено нот из файла: %d\n", score.count);

    int total_samples = 0;
    for (int i = 0; i < score.count; i++) {
        total_samples += (int)(score.notes[i].duration * SAMPLE_RATE);
    }

    int16_t *buffer = (int16_t *)malloc(total_samples * sizeof(int16_t));
    if (!buffer) {
        printf("Ошибка выделения памяти!\n");
        free_score(&score);
        return 1;
    }
    ADSREnvelope my_adsr = {
        .attack = 0.5f,
        .decay = 0.2f,
        .sustain = 0.7f,
        .release = 1.0f
    };

    int current_sample_offset = 0;
    for (int i = 0; i < score.count; i++) {
        int note_samples = (int)(score.notes[i].duration * SAMPLE_RATE);
        
        // Создаем временный буфер для одной ноты
        int16_t *note_buffer = (int16_t *)malloc(note_samples * sizeof(int16_t));
        generate_wave(note_buffer, note_samples, score.notes[i].frequency, score.notes[i].wave_type, 0.7f, my_adsr);
        for (int j = 0; j < note_samples; j++) {
            buffer[current_sample_offset + j] = note_buffer[j];
        }

        current_sample_offset += note_samples;
        free(note_buffer);
    }

    DelayEffect my_delay;
    delay_init(&my_delay, 0.25f, 0.4f, 0.5f, SAMPLE_RATE);
    delay_process(&my_delay, buffer, total_samples);
    delay_free(&my_delay);
    save_wav("full_song.wav", buffer, total_samples);

    free(buffer);
    free_score(&score);

    printf("Готово! Файл 'full_song.wav' сохранен.\n");
    return 0;
}