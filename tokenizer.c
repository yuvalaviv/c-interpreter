#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "ast.h"


// Lexer function
Token *tokenize(const char *source, int *num_tokens, Token *tokens) {
    
    *num_tokens = 0;

    int i = 0;
    while (source[i] != '\0') {

        if (isspace(source[i])) {
            i++;
            continue;
        }

        // Numbers
        if (isdigit(source[i])) {
            int j = 0;
            char buffer[64];
            while (isdigit(source[i])) {
                buffer[j++] = source[i++];
            }
            buffer[j] = '\0';
            tokens[*num_tokens].type = TOKEN_NUMBER;
            strcpy(tokens[*num_tokens].value, buffer);
            (*num_tokens)++;
            continue;
        }

        // Identifiers / keywords
        if (isalpha(source[i])) {
            int j = 0;
            char buffer[64];
            while (isalnum(source[i])) {
                buffer[j++] = source[i++];
            }
            buffer[j] = '\0';

            if (strcmp(buffer, "print") == 0) {
                tokens[*num_tokens].type = TOKEN_PRINT;
            } else {
                tokens[*num_tokens].type = TOKEN_IDENTIFIER;
            }
            strcpy(tokens[*num_tokens].value, buffer);
            (*num_tokens)++;
            continue;
        }

        // Operators and symbols
        switch (source[i]) {
            case '+': tokens[*num_tokens].type = TOKEN_PLUS; tokens[(*num_tokens)++].value[0] = '+'; break;
            case '-': tokens[*num_tokens].type = TOKEN_MINUS; tokens[(*num_tokens)++].value[0] = '-'; break;
            case '*': tokens[*num_tokens].type = TOKEN_MULT; tokens[(*num_tokens)++].value[0] = '*'; break;
            case '/': tokens[*num_tokens].type = TOKEN_DIV; tokens[(*num_tokens)++].value[0] = '/'; break;
            case '=': tokens[*num_tokens].type = TOKEN_EQUAL; tokens[(*num_tokens)++].value[0] = '='; break;
            case '(': tokens[*num_tokens].type = TOKEN_LPAREN; tokens[(*num_tokens)++].value[0] = '('; break;
            case ')': tokens[*num_tokens].type = TOKEN_RPAREN; tokens[(*num_tokens)++].value[0] = ')'; break;
            default:
                printf("Unknown character: %c\n", source[i]);
                exit(1);
        }

        i++;
    }

    tokens[*num_tokens].type = TOKEN_EOF;
    strcpy(tokens[*num_tokens].value, "EOF");
    (*num_tokens)++;

    return tokens;
}