#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "lexer.h"
#include "parser.h"
#include "fio.h"
#include "applesilicon_bfdef.h" //todo: other instruction sets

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

    char *src = fio_rstream(fptr, &len);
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