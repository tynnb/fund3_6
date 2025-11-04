#ifndef FUNCS
#define FUNCS

#include <stddef.h>
#include <stdlib.h>

typedef struct StackNode {
    char bracket;
    struct StackNode* left;
    struct StackNode* right;
} StackNode;

typedef struct {
    StackNode* root;
    size_t size;
} BracketStack;

BracketStack* stack_create();
void stack_push(BracketStack* stack, char bracket);
char stack_pop(BracketStack* stack);
char stack_peek(const BracketStack* stack);
int stack_is_empty(const BracketStack* stack);
void stack_free(BracketStack* stack);
int check_brackets(const char *str);

#endif