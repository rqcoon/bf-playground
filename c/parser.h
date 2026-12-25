#pragma once

#include "lexer.h"

typedef enum {
    Move,
    Change,
    Put,
    Get,
    Loop
} InstructionType;

typedef struct Instruction Instruction;

typedef struct {
    Instruction *items;
    size_t count;
    size_t capacity;
} InstructionList;

struct Instruction {
    InstructionType type;

    union {
        int offset;
        InstructionList loop;
    } data;
};

typedef struct {
    InstructionList instructions;
} Program;

typedef struct {
    Lexer *lexer;
    Token current;
    size_t token_idx;
    const char *error;
} Parser;

typedef enum {
    PARSE_OK = 0,
    PARSE_OUT_OF_MEMORY,
    PARSE_CAPACITY_EXCEEDED,
    PARSE_UNEXPECTED_ITEM_IN_BAGGING_AREA,
    PARSE_UNEXPECTED_CLOSING_BRACKET,
    PARSE_UNCLOSED_LOOP
} ParseResult;

ParseResult parse(Lexer *lexer, Program *out);
void free_program(Program *program);