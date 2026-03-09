#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

//
// PARSER UTILITIES
//

Token *current(Parser *p) {
    // return the token at the current position
    return &p->tokens[p->position];
}

void advance(Parser *p) {
    // move to the next token
    if (p->position < p->count)
        p->position++;
}

//
// PARSE NUMBER
//

ASTNode *parse_number(Parser *p) {
    // Return AST node for a number token
    ASTNode *node = create_node(NODE_NUMBER);
    //convert token value to integer and store in node
    node->value = atoi(current(p)->value);

    advance(p);

    return node;
}


//
// PARSE VARIABLE
//

ASTNode *parse_variable(Parser *p) {
    // Return AST node for a variable token
    ASTNode *node = create_node(NODE_VARIABLE);
    // copy variable name from token to node
    strcpy(node->name, current(p)->value);

    advance(p);

    return node;
}


//
// PARSE EXPRESSION
//

ASTNode *parse_expression(Parser *p) {
    // Parse a simple expression (number, variable, or binary operation)
    ASTNode *left;
    // Start with a number or variable
    if (current(p)->type == TOKEN_NUMBER)
        left = parse_number(p);
    else
        left = parse_variable(p);
    // Check for binary operator    
    if (current(p)->type == TOKEN_PLUS || current(p)->type == TOKEN_MINUS || current(p)->type == TOKEN_MULT || current(p)->type == TOKEN_DIV) {

        ASTNode *node = create_node(NODE_BINARY);
        char *op = get_operator(current(p)->type);
        node->op = op[0];
        advance(p);
        // Parse the right-hand side of the binary operation
        ASTNode *right;
        // Right side can also be a number or variable
        if (current(p)->type == TOKEN_NUMBER)
            right = parse_number(p);
        else
            right = parse_variable(p);
        // Set left and right children of the binary node
        node->left = left;
        node->right = right;

        return node;
    }

    return left;
}


//
// PARSE ASSIGNMENT
//

ASTNode *parse_assignment(Parser *p) {
    // Parse an assignment statement like "x = 5 + 3"
    ASTNode *node = create_node(NODE_ASSIGN);

    strcpy(node->name, current(p)->value);

    advance(p); // variable
    advance(p); // '='

    node->right = parse_expression(p);

    return node;
}


//
// PARSE PRINT
//

ASTNode *parse_print(Parser *p) {
    // Parse a print statement like "print(x + 2)"
    advance(p); // print
    advance(p); // (

    ASTNode *node = create_node(NODE_PRINT);

    node->left = parse_expression(p);

    advance(p); // )

    return node;
}


//
// PARSE STATEMENT
//

ASTNode *parse_statement(Parser *p) {
    // Determine the type of statement based on the current token
    if (current(p)->type == TOKEN_IDENTIFIER)
        return parse_assignment(p);

    if (current(p)->type == TOKEN_PRINT)
        return parse_print(p);

    return NULL;
}


ASTNode* get_ast(Token *tokens, int count) {
    // Main function to parse tokens into an AST
    Parser parser;
    parser.tokens = tokens;
    parser.position = 0;
    parser.count = count;

    while(current(&parser)->type != TOKEN_EOF) {
        ASTNode *node = parse_statement(&parser);
        return node;
    }

    return 0;
}