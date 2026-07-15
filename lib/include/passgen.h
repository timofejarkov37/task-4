/*
 * Интерфейс генерации паролей.
 *
 * Ярков Тимофей Сергеевич
 * МК-101
 */

#ifndef PASSGEN_H
#define PASSGEN_H

#include "args.h"

/* Длина пароля по умолчанию, если не задана ни -n, ни -minl/-maxl */
#define DEFAULT_PASSWORD_LENGTH 8

/*Генерирует и выводит пароли согласно параметрам params.*/
int generate_passwords(const GenParams *params);

#endif 