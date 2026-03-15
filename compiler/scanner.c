#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"
#include <ctype.h>

// Forward declarations
static char advance(Scanner* s);
static void skip_whitespace(Scanner* s);
static void scan_string(Scanner* s);
static void scan_number(Scanner* s);


void  scanner_init(Scanner* s, const char* source){
    if (!source || source[0] == '\0') {
        fprintf(stderr, "Lexer error: empty source\n");
        exit(EXIT_FAILURE);
    }

    s->source = source;
    s->curr_pos = 0;
    s->line = 1;
    s->col = 1;
}

Token scanner_next(Scanner* s){
    Token t;
    t.start = s->curr_pos;
    t.line = s->line;
    t.col = s->col;

    char c = advance(s);
    if(c == ' ' || c == '\t'){
        skip_whitespace(s);
        t.length = s->curr_pos - t.start;
    } else if (c == '"'){
        t.start = s->curr_pos;
        scan_string(s);
        t.length = s->curr_pos - t.start;
        t.type = TOKEN_STRING;
        // advance the closing double quotes
        s->curr_pos++;
        s->col++;
    } else if (isdigit(c)){
        scan_number(s);
        t.length = s->curr_pos - t.start;
        t.type = TOKEN_NUMBER;
    }
    

    return t;
}

static char advance(Scanner* s) {
    char c = s->source[s->curr_pos];
    s->curr_pos++;
    s->col++;
    return c;
}

static void skip_whitespace(Scanner* s) {
    char c;
    while ((c = s->source[s->curr_pos]) == ' ' || c == '\t') {
        s->curr_pos++;
        s->col++;
    }
}

static void scan_string(Scanner* s) {
    char c;
    while ((c = s->source[s->curr_pos]) != '"' ) {
        s->curr_pos++;
        s->col++;
    }
}

static char peek(Scanner* s){
    return s->source[s->curr_pos + 1];
}

static void scan_number(Scanner* s) {
    char c = s->source[s->curr_pos];
    while (isdigit(c) || (c == '.' && isdigit(peek(s)))) {
        s->curr_pos++;
        s->col++;
        c = s->source[s->curr_pos];
    }
}

