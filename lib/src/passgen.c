/*
 * Реализация генерации паролей и формирования алфавита.
 *
 * Ярков Тимофей Сергеевич
 * МК-101
 */

#include "passgen.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* Строковые наборы символов */
#define SET_LOWER   "abcdefghijklmnopqrstuvwxyz"
#define SET_UPPER   "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define SET_DIGIT   "0123456789"
#define SET_SPEC    "!@#$%^&*()-_=+[]{}|;:,.<>?"


static int build_alphabet(const char *c_flags, char *buf, int buf_size)
{
    buf[0] = '\0';
    int len = 0;

    for (const char *p = c_flags; *p; p++) {
        const char *src = NULL;
        switch (*p) {
            case 'a': src = SET_LOWER;  break;
            case 'A': src = SET_UPPER;  break;
            case 'D': src = SET_DIGIT;  break;
            case 'S': src = SET_SPEC;   break;
            default:
                fprintf(stderr, "Error: unknown flag '%c' in -C\n", *p);
                return -1;
        }
        int slen = (int)strlen(src);
        if (len + slen >= buf_size) {
            fprintf(stderr, "Error: alphabet is too long\n");
            return -1;
        }
        memcpy(buf + len, src, slen);
        len += slen;
        buf[len] = '\0';
    }

    return len;
}

static void dedup_alphabet(char *alpha)
{
    int seen[256] = {0};
    int j = 0;
    for (int i = 0; alpha[i]; i++) {
        unsigned char c = (unsigned char)alpha[i];
        if (!seen[c]) {
            seen[c] = 1;
            alpha[j++] = alpha[i];
        }
    }
    alpha[j] = '\0';
}
}