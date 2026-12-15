#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SongScore parse_score_file(const char *filename) {
    SongScore score;
    score.notes = NULL;
    score.count = 0;
    score.default_tempo = 120;

    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка: не удалось открыть файл партитуры %s\n", filename);
        return score;
    }

    char line[256];
    int capacity = 10;
    score.notes = (NoteCommand *)malloc(capacity * sizeof(NoteCommand));

    // Построчно читаем текстовый файл
    while (fgets(line, sizeof(line), file)) {
        // Пропускаем пустые строки и комментарии
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '#') {
            continue;
        }
        int tempo_val;
        if (sscanf(line, "TEMPO: %d", &tempo_val) == 1 || sscanf(line, "TEMPO %d", &tempo_val) == 1) {
            if (tempo_val > 0) {
                score.default_tempo = tempo_val;
            }
            continue;
        }

        char wave_str[32];
        double freq;
        float dur;

        if (sscanf(line, "%s %lf %f", wave_str, &freq, &dur) == 3) {
            if (score.count >= capacity) {
                capacity *= 2;
                score.notes = (NoteCommand *)realloc(score.notes, capacity * sizeof(NoteCommand));
            }

            WaveType type = WAVE_SINE;
            if (strcmp(wave_str, "SQUARE") == 0) type = WAVE_SQUARE;
            else if (strcmp(wave_str, "SAW") == 0) type = WAVE_SAW;

            score.notes[score.count].wave_type = type;
            score.notes[score.count].frequency = freq;
            score.notes[score.count].duration = dur;
            score.notes[score.count].is_rest = 0;
            score.count++;
        }
        else if (sscanf(line, "REST %f", &dur) == 1) {
            if (score.count >= capacity) {
                capacity *= 2;
                score.notes = (NoteCommand *)realloc(score.notes, capacity * sizeof(NoteCommand));
            }

            score.notes[score.count].frequency = 0.0;
            score.notes[score.count].duration = dur;
            score.notes[score.count].is_rest = 1;
            score.count++;
        }
    }

    fclose(file);
    return score;
}

void free_score(SongScore *score) {
    if (score->notes) {
        free(score->notes);
        score->notes = NULL;
    }
    score->count = 0;
}