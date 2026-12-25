#include <stddef.h>

#include "lexer.h"

char lpeek(Lexer *lexer) {
    if (lexer->cursor >= lexer->length) {
        return '\0';
    }

    return lexer->src[lexer->cursor];
}

char ladvance(Lexer *lexer) {
    if (lexer->cursor >= lexer->length) {
        return '\0';
    }

    return lexer->src[lexer->cursor++];
}

Token next_token(Lexer *lexer) {
    while (1) {
        char c = lpeek(lexer);

        switch (c) {
            case '>':
                ladvance(lexer);
                return (Token){MoveRight, '>'};

            case '<':
                ladvance(lexer);
                return (Token){MoveLeft, '<'};

            case '+':
                ladvance(lexer);
                return (Token){Increment, '+'};

            case '-':
                ladvance(lexer);
                return (Token){Decrement, '-'};

            case '.':
                ladvance(lexer);
                return (Token){Output, '.'};

            case ',':
                ladvance(lexer);
                return (Token){Input, ','};

            case '[':
                ladvance(lexer);
                return (Token){LoopStart, '['};

            case ']':
                ladvance(lexer);
                return (Token){LoopEnd, ']'};

            case '\0':
                return (Token){TokenEOF, '\0'};

            default:
                ladvance(lexer);
                break;
        }
    }
}