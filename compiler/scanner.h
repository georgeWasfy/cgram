#ifndef SCANNER_H
#define SCANNER_H

/* One entry per terminal symbol in grammar.txt */
typedef enum {
    TOKEN_EOF,
    /* Keywords */
    TOKEN_DATA, TOKEN_AES, TOKEN_GEOM, TOKEN_STAT,
    TOKEN_FACET, TOKEN_TITLE, TOKEN_XLAB, TOKEN_YLAB,
    TOKEN_THEME, TOKEN_WIDTH, TOKEN_HEIGHT,
    /* Punctuation */
    TOKEN_COLON, TOKEN_EQUALS, TOKEN_PLUS, TOKEN_COMMA,
    TOKEN_TILDE,   /* ~ used in facet: wrap(~col) */
    TOKEN_LPAREN, TOKEN_RPAREN,
    /* Literals */
    TOKEN_IDENTIFIER,   /* column names, geom names, filenames */
    TOKEN_STRING,       /* double-quoted strings: "My Title" */
    TOKEN_NUMBER,       /* integers and decimals: 30, 0.5 */
    /* Whitespace structure */
    TOKEN_NEWLINE,
    TOKEN_INDENT,       /* 2-space indent inside aes: block */
    TOKEN_ERROR
} TokenType;

typedef struct {
    TokenType  type;
    int        start;   // index in source
    int        length;  // length of token combining those gets me the lexem
    int        line;
    int        col;
} Token;

typedef struct {
    const char* source;
    int         curr_pos;
    int         line;
    int         col;
} Scanner;

void  scanner_init(Scanner* s, const char* source);
Token scanner_next(Scanner* s);
// void  token_free(Token* t);
const char* token_type_name(TokenType t); /* for debug output */

#endif