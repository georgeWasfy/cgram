#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "scanner.h"
// void test_keywords() {
//     const char* src = "data: sales.csv\n";
//     Scanner s;
//     scanner_init(&s, src);

//     Token t = scanner_next(&s);
//     assert(t.type == TOKEN_DATA);
//     token_free(&t);

//     t = scanner_next(&s);
//     assert(t.type == TOKEN_COLON);
//     token_free(&t);

//     t = scanner_next(&s);
//     char* lexem = (char*) malloc(t.length + 1);
//     if (!lexem) return NULL; // allocation failed

//     strncpy(lexem, t.start, t.length);
//     lexem[t.length] = '\0';
//     assert(t.type == TOKEN_IDENTIFIER);
//     assert(strcmp(lexem, "sales.csv") == 0);
//     token_free(&t);
// }

void token_print(Token* t) {
    printf("Token {\n");
    printf("  start: %d\n", t->start);
    printf("  length: %d\n", t->length);
    printf("  line: %d\n", t->line);
    printf("  col: %d\n", t->col);
    printf("  type: %d\n", t->type);
    printf("}\n");
}

void test_empty_space_and_string() {
    const char* src = "   \"test\"    \n";
    Scanner s;
    scanner_init(&s, src);

    Token t = scanner_next(&s);
    token_print(&t);
    t = scanner_next(&s);
    token_print(&t);

    char* lexem = (char*) malloc(t.length + 1);
    if (!lexem) return;

    strncpy(lexem, src + t.start, t.length);
    lexem[t.length] = '\0'; 

    assert(t.type == TOKEN_STRING);
    assert(strcmp(lexem, "test") == 0);

    free(lexem);
}

void test_number() {
    const char* src = "123.12\n";
    Scanner s;
    scanner_init(&s, src);

    Token t = scanner_next(&s);
    token_print(&t);

    assert(t.type == TOKEN_NUMBER);
}
int main() { 
    test_number(); 
    printf("Test passed!\n");
    return 0; 
}

