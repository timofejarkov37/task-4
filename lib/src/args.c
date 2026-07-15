/*
 * Описание файла: Реализация разбора аргументов командной строки.
 * 
 * Ярков Тимофей Сергеевич
 * Группа
 */

#include "args.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void params_init(GenParams *params)
{
    memset(params, 0, sizeof(*params));
    strncpy(params->separators, DEFAULT_SEPS, MAX_SEP - 1);
}


static int is_positive_int(const char *s)
{
    if (!s || *s == '\0') return 0;
    if (strlen(s) > 9) return 0; 
    for (const char *p = s; *p; p++) {
        if (!isdigit(*p)) return 0; 
    }
    return atoi(s) > 0;
}

static int is_sep(char c, const char *seps)
{
    return strchr(seps, c) != NULL;
}

static const char *value_in_token(const char *rest, const char *seps)
{
    if (!rest || *rest == '\0') return NULL;
    if (is_sep(*rest, seps)) rest++;
    if (*rest == '\0') return NULL;
    return rest;
}


}