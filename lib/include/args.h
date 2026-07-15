/*
 * Интерфейс разбора аргументов командной строки.
 *
 * Ярков Тимофей Сергеевич
 * МК-101
 */

#ifndef ARGS_H
#define ARGS_H

/* Максимальная длина алфавита и пароля */
#define MAX_ALPHABET 512
#define MAX_SEP      16

/* Стандартные разделители (= и :) */
#define DEFAULT_SEPS "=:"

/* Структура разобранных параметров генерации паролей. */
typedef struct {
    int minl;       /* минимальная длина */
    int maxl;       /* максимальная длина */
    int n;          /* фиксированная длина */
    int count;      /* количество паролей */

    char alphabet[MAX_ALPHABET]; /* алфавит символов */
    char c_flags[5];             /* флаги для -C (строка из a/A/D/S) */

    int set_minl;
    int set_maxl;
    int set_n;
    int set_count;
    int set_alphabet;
    int set_C;

    char separators[MAX_SEP];  /* текущие допустимые разделители */
} GenParams;

// Разбирает аргументы командной строки.
int parse_args(int argc, char *argv[], GenParams *params);

// Инициализирует структуру GenParams значениями по умолчанию.
void params_init(GenParams *params);

#endif /* ARGS_H */