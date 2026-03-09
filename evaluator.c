#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

typedef struct {
    char name[32];
    int value;
} Variable;

// Simple variable storage (max 100 variables)
Variable variables[100];
int var_count = 0;


void set_variable(char *name, int value)
{
    // update variable if it already exists,
    // otherwise add new variable
    for(int i=0;i<var_count;i++)
    {
        if(strcmp(variables[i].name, name) == 0)
        {
            variables[i].value = value;
            return;
        }
    }

    strcpy(variables[var_count].name, name);
    variables[var_count].value = value;

    var_count++;
}


int get_variable(char *name)
{
    //Return the value of a variable, or exit if not found
    for(int i=0;i<var_count;i++)
    {
        if(strcmp(variables[i].name, name) == 0)
            return variables[i].value;
    }

    printf("Undefined variable %s\n", name);
    exit(1);
}


int eval(ASTNode *node)
{
    // Evaluate the AST node and return its value
    switch(node->type)
    {

        case NODE_NUMBER:
        // Return the value of a number node
            return node->value;

        case NODE_VARIABLE:
        // Return the value of a variable node
            return get_variable(node->name);

        case NODE_BINARY:
        {// Evaluate left and right subtrees and apply the operator
            int left = eval(node->left);
            int right = eval(node->right);

            if(node->op == '+') return left + right;
            if(node->op == '-') return left - right;
            if(node->op == '*') return left * right;
            if(node->op == '/') return left / right;
        }

        case NODE_ASSIGN:
        {// Evaluate the right subtree and assign to the variable
            int value = eval(node->right);
            set_variable(node->name, value);
            return value;
        }

        case NODE_PRINT:
        {// Evaluate the left subtree and print its value
            int value = eval(node->left);
            printf("%d\n", value);
            return value;
        }

    }

    return 0;
}