#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "lexer.h"
#include "parser.h"

#define READ_CAPACITY 64

void print_ilist(InstructionList *list);

void print_instruction(Instruction *is) {
    printf("Instruction type: %d\n", is->type);

    switch (is->type) {
        case Move:
        case Change:
            printf("Offset: %d\n", is->data.offset);
            break;

        case Loop:
            printf("Loop:\n");
            print_ilist(&is->data.loop);
            break;

        case Put:
            printf("Put\n");
            break;
        
        case Get:
            printf("Get\n");
            break;

        default:
            printf("Unknown instruction type\n");
            break;
    }
}

void print_ilist(InstructionList *list) {
    for (size_t i = 0; i < list->count; i++) {
        print_instruction(&list->items[i]);
    }
}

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

Lexer new_lexer(char *str, size_t len) {
    Lexer l = (Lexer){
        .length = len,
        .cursor = 0,
        .src = str
    };

    return l;
}

int do_shit(char* fpath) {
    size_t len = 0;

    FILE* fptr = fopen(fpath, "r");
    if (!fptr) exit(-1);

    char *src = r_stream(fptr, &len);
    Lexer l = new_lexer(src, len);

    printf("Lexer --\n src: %s\n len: %zu\n", l.src, l.length);

    Program p;
    ParseResult result = parse(&l, &p);

    if (result != PARSE_OK) {
        printf("some fuck shit happened with the parser idk\n");
        free_program(&p);
        return 1;
    }

    print_ilist(&p.instructions);

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
		printf("ERR: no source code file specified\n");
		exit(-1);
	}
    
    return do_shit(argv[1]);
}