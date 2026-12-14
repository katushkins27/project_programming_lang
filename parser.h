#ifndef PARSER_H
#define PARSER_H

#include "synth.h"

// Структура для одной ноты, прочитанной из файла
typedef struct {
    double frequency;
    float duration;
    WaveType wave_type;
    int is_rest;
} NoteCommand;

// Структура для всей песни
typedef struct {
    NoteCommand *notes;
    int count;
    int default_tempo;
} SongScore;

SongScore parse_score_file(const char *filename);
void free_score(SongScore *score);

#endif