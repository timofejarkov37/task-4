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

static int validate_c_flags(const char *flags)
{
    const char *valid = "aADS";
    int seen[256] = {0};

    if (!flags || *flags == '\0') {
        fprintf(stderr, "Error: option -C requires an argument from {a,A,D,S}.\n");
        return 0;
    }

    for (const char *p = flags; *p; p++) {
        if (!strchr(valid, *p)) {
            fprintf(stderr, "Error: invalid character '%c' in -C (valid: a, A, D, S).\n", *p);
                    return 0;
        }
        if (seen[*p]) { 
            fprintf(stderr, "Error: character '%c' in -C is duplicated.\n", *p);
            return 0;
        }
        seen[*p] = 1;
    }
    return 1;
}

int parse_args(int argc, char *argv[], GenParams *params)
{
    params_init(params);

    for (int i = 1; i < argc; i++) {
        const char *tok = argv[i];
        const char *val = NULL; 

        if (tok[0] != '-') continue;

        const char *opt = tok + 1; 

        if (opt[0] == 'D') {
            const char *v = value_in_token(opt + 1, params->separators);
            if (!v) {
                if (opt[1] != '\0') {
                    params->separators[0] = opt[1];
                    params->separators[1] = '\0';
                    continue;
                }
                if (i + 1 >= argc) {
                    fprintf(stderr, "Error: option -D requires a separator character.\n");
                    return -1;
                }
                val = argv[++i];
            } else {
                val = v;
            }
            if (val[0] == '\0' || val[1] != '\0') {
                fprintf(stderr, "Error: -D expects exactly one character.\n");
                return -1;
            }
            params->separators[0] = val[0];
            params->separators[1] = '\0';
            continue;
        }

        if (opt[0] == 'd') {
            const char *v = value_in_token(opt + 1, params->separators);
            if (!v) {
                if (opt[1] != '\0') {
                    char sym = opt[1];
                    size_t len = strlen(params->separators);
                    if (!strchr(params->separators, sym) && len + 1 < MAX_SEP) {
                        params->separators[len]     = sym;
                        params->separators[len + 1] = '\0';
                    }
                    continue;
                }
                if (i + 1 >= argc) {
                    fprintf(stderr, "Error: option -d requires a separator character.\n");
                    return -1;
                }
                val = argv[++i];
            } else {
                val = v;
            }
            if (val[0] == '\0' || val[1] != '\0') {
                fprintf(stderr, "Error: -d expects exactly one character.\n");
                return -1;
            }
            size_t len = strlen(params->separators);
            if (!strchr(params->separators, val[0]) && len + 1 < MAX_SEP) {
                params->separators[len]     = val[0];
                params->separators[len + 1] = '\0';
            }
            continue;
        }

        if (strncmp(opt, "minl", 4) == 0) {
            if (params->set_minl) {
                fprintf(stderr, "Error: duplicate option -minl\n");
                return -1;
            }
            val = value_in_token(opt + 4, params->separators);
            if (!val && i + 1 < argc) val = argv[++i];
            if (!is_positive_int(val)) {
                fprintf(stderr, "Error: -minl requires a positive numeric value.\n");
                return -1;
            }
            params->minl     = atoi(val);
            params->set_minl = 1;
            continue;
        }

        if (strncmp(opt, "maxl", 4) == 0) {
            if (params->set_maxl) {
                fprintf(stderr, "Error: duplicate option -maxl\n");
                return -1;
            }
            val = value_in_token(opt + 4, params->separators);
            if (!val && i + 1 < argc) val = argv[++i];
            if (!is_positive_int(val)) {
                fprintf(stderr, "Error: -maxl requires a positive numeric value.\n");
                return -1;
            }
            params->maxl     = atoi(val);
            params->set_maxl = 1;
            continue;
        }

        if (opt[0] == 'n') {
            if (params->set_n) {
                fprintf(stderr, "Error: duplicate option -n\n");
                return -1;
            }
            val = value_in_token(opt + 1, params->separators);
            if (!val && i + 1 < argc) val = argv[++i];
            if (!is_positive_int(val)) {
                fprintf(stderr, "Error: -n requires a positive numeric value.\n");
                return -1;
            }
            params->n     = atoi(val);
            params->set_n = 1;
            continue;
        }

        if (opt[0] == 'c') {
            if (params->set_count) {
                fprintf(stderr, "Error: duplicate option -c\n");
                return -1;
            }
            val = value_in_token(opt + 1, params->separators);
            if (!val && i + 1 < argc) val = argv[++i];
            if (!is_positive_int(val)) {
                fprintf(stderr, "Error: -c requires a positive numeric value.\n");
                return -1;
            }
            params->count     = atoi(val);
            params->set_count = 1;
            continue;
        }

        if (opt[0] == 'C') {
            if (params->set_C) {
                fprintf(stderr, "Error: duplicate option -C\n");
                return -1;
            }
            val = value_in_token(opt + 1, params->separators);
            if (!val && i + 1 < argc) val = argv[++i];
            if (!val || *val == '\0') {
                fprintf(stderr, "Error: option -C requires an argument (a/A/D/S).\n");
                return -1;
            }
            if (!validate_c_flags(val)) return -1;
            strncpy(params->c_flags, val, sizeof(params->c_flags) - 1);
            params->c_flags[sizeof(params->c_flags) - 1] = '\0';
            params->set_C = 1;
            continue;
        }

        if (opt[0] == 'a') {
            if (params->set_alphabet) {
                fprintf(stderr, "Error: duplicate option -a\n");
                return -1;
            }
            const char *rest = opt + 1;
            if (*rest != '\0' && is_sep(*rest, params->separators)) rest++;

            const char *alpha_val = NULL;
            if (*rest != '\0') {
                alpha_val = rest;
            } else {
                if (i + 1 >= argc) {
                    fprintf(stderr, "Error: option -a requires an alphabet argument.\n");
                    return -1;
                }
                alpha_val = argv[++i];
            }
            if (strlen(alpha_val) >= MAX_ALPHABET) {
                fprintf(stderr, "Error: alphabet is too long (max %d characters).\n", MAX_ALPHABET - 1);
                return -1;
            }
            strncpy(params->alphabet, alpha_val, MAX_ALPHABET - 1);
            params->alphabet[MAX_ALPHABET - 1] = '\0';
            params->set_alphabet = 1;
            continue;
        }
    }


    if (params->set_minl != params->set_maxl) {
        fprintf(stderr, "Error: options -minl and -maxl must be specified together.\n");
        return -1;
    }
    if (params->set_minl && params->set_n) {
        fprintf(stderr, "Error: option -n is incompatible with -minl/-maxl.\n");
        return -1;
    }
    if (params->set_minl && params->minl > params->maxl) {
        fprintf(stderr, "Error: -minl (%d) cannot be greater than -maxl (%d).\n", params->minl, params->maxl);
        return -1;
    }
    if (params->set_alphabet && params->set_C) {
        fprintf(stderr, "Error: options -a and -C are incompatible.\n");
        return -1;
    }
    if (!params->set_count) {
        params->count = 1;
    }

    return 0;
}