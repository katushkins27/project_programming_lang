#ifndef PARSER_H
#define PARSER_H

#include "synth.h"

// Структура для одной ноты, прочитанной из файла
typedef struct {
    double frequency;
    float duration;
    WaveType wave_type;
} NoteCommand;

// Структура для всей песни
typedef struct {
    NoteCommand *notes;
    int count;
} SongScore;

SongScore parse_score_file(const char *filename);
void free_score(SongScore *score);

#endif