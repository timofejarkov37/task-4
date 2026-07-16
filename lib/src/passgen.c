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

int generate_passwords(const GenParams *params)
{
    char alphabet[MAX_ALPHABET];

    if (params->set_alphabet) {
        strncpy(alphabet, params->alphabet, MAX_ALPHABET - 1);
        alphabet[MAX_ALPHABET - 1] = '\0';
        dedup_alphabet(alphabet);
    } else if (params->set_C) {
        if (build_alphabet(params->c_flags, alphabet, MAX_ALPHABET) < 0) return -1;
    } else {
        if (build_alphabet("aADS", alphabet, MAX_ALPHABET) < 0) return -1;
    }

    int alpha_len = (int)strlen(alphabet);
    if (alpha_len == 0) {
        fprintf(stderr, "Error: resulting alphabet is empty\n");
        return -1;
    }

    srand((unsigned int)time(NULL));

    for (int k = 0; k < params->count; k++) {
        int len;
        if (params->set_n) {
            len = params->n;
        } else if (params->set_minl) {
            len = params->minl + rand() % (params->maxl - params->minl + 1);
        } else {
            len = DEFAULT_PASSWORD_LENGTH;
        }
        for (int j = 0; j < len; j++) {
            putchar(alphabet[rand() % alpha_len]);
        }
        putchar('\n');
    }

    return 0;
}