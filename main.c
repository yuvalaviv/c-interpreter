#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "tokenizer.c"
#include "parser.c"
#include "evaluator.c"

int main() {
    Token *tokens = malloc(sizeof(Token) * 1024); // max 1024 tokens
    printf("Mini C-style interpreter (type 'exit' to quit)\n");
    char line[256];
    int token_count;
    while(1){
        printf("> ");
        if(!fgets(line,sizeof(line),stdin)) break;
        if(strncmp(line,"exit",4)==0) break;
        Token *tokens = tokenize(line, &token_count, tokens);
        ASTNode* ast = get_ast(tokens, token_count);
        eval(ast);
    }
    free(tokens);
    return 0;
}