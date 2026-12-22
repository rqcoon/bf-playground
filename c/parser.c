#include <stdlib.h>
#include <stdbool.h>

#include "parser.h"
#include "lexer.h"

void advance(Parser *parser) {
    parser->current = next_token(parser->lexer);
    if (parser->current.type != TokenEOF) {
        parser->token_idx++;
    }
}

bool count_tokens(Lexer *lexer, size_t *count) {
    Lexer scan = *lexer;
    *count = 0;

    while (1) {
        Token token = next_token(&scan);
        if (token.type == TokenEOF) {
            return true;
        }

        if (*count == SIZE_MAX) {
            return false;
        }

        (*count)++;
    }
}

bool append_instruction(InstructionList *list, Instruction instruction) {
    if (list->count >= list->capacity) {
        return false;
    }

    list->items[list->count++] = instruction;
    return true;
}

bool append_op(InstructionList *list, InstructionType type, int32_t offset) {
    if (list->count > 0) {
        Instruction *previous = &list->items[list->count - 1];
        if (previous->type == type) {
            if ((offset > 0 && previous->data.offset > INT32_MAX - offset) ||
                (offset < 0 && previous->data.offset < INT32_MIN - offset)) {
                    return false;
                }
            previous->data.offset += offset;

            if (previous->data.offset == 0) {
                list->count--;
            }

            return true;
        }
    }

    return append_instruction(list, (Instruction) {
        .type = type,
        .data.offset = offset
    });
}

ParseResult parse_instructions(Parser *parser, InstructionList *out, bool in, size_t capacity) {
    
    *out = (InstructionList){0};

    if (capacity > 0) {
        if (capacity > SIZE_MAX / sizeof(Instruction)) {
            return PARSE_CAPACITY_EXCEEDED;
        }

        out->items = calloc(capacity, sizeof(Instruction));

        if (out->items == NULL) {
            return PARSE_OUT_OF_MEMORY;
        }

        out->capacity = capacity;
    }

    while (parser->current.type != TokenEOF) {
        Token token = parser->current;
        advance(parser);

        switch (token.type) {
            case MoveRight:
                if (!append_op(out, Move, 1)) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case MoveLeft:
                if (!append_op(out, Move, -1)) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case Increment:
                if (!append_op(out, Change, 1)) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case Decrement:
                if (!append_op(out, Change, -1)) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case Output:
                if (!append_instruction(out, (Instruction){.type = Put})) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case Input:
                if (!append_instruction(out, (Instruction){.type = Get})) {
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }
                break;
            case LoopStart:
                InstructionList nest = {0};

                ParseResult result = parse_instructions(parser, &nest, true, capacity);

                if (result != PARSE_OK) {
                    free_ilist(out);
                    return result;
                }

                if (!append_instruction(out, (Instruction){
                    .type = Loop,
                    .data.loop = nest
                })) {
                    free_ilist(&nest);
                    free_ilist(out);
                    return PARSE_CAPACITY_EXCEEDED;
                }

                break;
            
            case LoopEnd:
                if (!in) {
                    free_ilist(out);
                    return PARSE_UNEXPECTED_CLOSING_BRACKET;
                }

                return PARSE_OK;
            
            default:
                free_ilist(out);
                return PARSE_UNEXPECTED_ITEM_IN_BAGGING_AREA;
        }
    }

    if (in) {
        free_ilist(out);
        return PARSE_UNCLOSED_LOOP;
    }

    return PARSE_OK;

}

ParseResult parse(Lexer *lexer, Program *out) {
    *out = (Program){0};
    size_t token_count = 0;

    if (!count_tokens(lexer, &token_count)) {
        return PARSE_CAPACITY_EXCEEDED;
    }

    Parser parser = {
        .lexer = lexer
    };

    advance(&parser);

    return parse_instructions(&parser, &out->instructions, false, token_count);
}

void free_ilist(InstructionList *list) {
    if (!list) {
        return;
    }

    for (size_t i = 0; i < list->count; i++) {
        if (list->items[i].type == Loop) {
            free_ilist(&list->items[i].data.loop);
        }
    }

    free(list->items);
    *list = (InstructionList){0};
}

void free_program(Program *p) {
    if (!p) {
        return;
    }

    free_ilist(&p->instructions);
}