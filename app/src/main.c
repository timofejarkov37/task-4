/*
 * Точка входа программы генерации паролей.
 * Разбирает аргументы командной строки и запускает генерацию.
 *
 * Ярков Тимофей Сергеевич
 * МК-101
 */

#include "args.h"
#include "passgen.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    GenParams params;

    if (parse_args(argc, argv, &params) != 0) {
        return EXIT_FAILURE;
    }

    if (generate_passwords(&params) != 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
