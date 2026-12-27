#include <stddef.h>
#include <stdio.h>

#include "fio.h"

char *fio_rstream(FILE* fptr, size_t *len) {
    size_t capacity;
    capacity = READ_CAPACITY;
    char *str = malloc(READ_CAPACITY);
    if (!str) {
        return NULL;
    }

    char c;
    while ((c = fgetc(fptr)) != EOF) {
        if (*len + 1 >= capacity) {
            capacity *= 2;
            char *tmp = realloc(str, capacity);
            if (!tmp) {
                free(str);
                return NULL;
            }

            str = tmp;
        }

        str[(*len)++] = (char)c;
    }

    str[(*len)] = '\0';

    return str;
}