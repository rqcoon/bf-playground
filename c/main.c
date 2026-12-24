#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "lexer.h"
#include "parser.h"

#define READ_CAPACITY 64

char *r_stream(FILE* fptr, size_t *len) {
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

int do_shit(char* fpath) {
    size_t len = 0;

    FILE* fptr = fopen(fpath, "r");
    if (!fptr) exit(-1);

    printf("%s ", r_stream(fptr, &len));
    printf("%zu\n", len);

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
		printf("ERR: no source code file specified\n");
		exit(-1);
	}
    
    return do_shit(argv[1]);
}