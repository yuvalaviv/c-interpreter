#include <stdlib.h>
#ifndef AST_H
#define AST_H

typedef enum {
    NODE_NUMBER,
    NODE_VARIABLE,
    NODE_BINARY,
    NODE_ASSIGN,
    NODE_PRINT
} NodeType;

typedef enum {
    TOKEN_NUMBER,
    TOKEN_IDENTIFIER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULT,
    TOKEN_DIV,
    TOKEN_EQUAL,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_PRINT,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[64];
} Token;

typedef struct ASTNode {

    NodeType type;

    int value;
    char name[32];
    char op;

    struct ASTNode *left;
    struct ASTNode *right;

} ASTNode;

//
// PARSER STRUCT
//

typedef struct {
    Token *tokens;
    int position;
    int count;
} Parser;


//
// AST HELPERS
//

ASTNode *create_node(NodeType type) {

    ASTNode *node = malloc(sizeof(ASTNode));

    node->type = type;
    node->left = NULL;
    node->right = NULL;

    return node;
}

char *get_operator(TokenType type) {
    switch(type) {
        case TOKEN_PLUS: return "+";
        case TOKEN_MINUS: return "-";
        case TOKEN_MULT: return "*";
        case TOKEN_DIV: return "/";
        default: return "";
    }
}
#endif