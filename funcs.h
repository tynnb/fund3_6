#ifndef FUNCS
#define FUNCS

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char *data;
    int top;
    int capacity;
} Stack;

void init_stack(Stack *stack, int capacity);
void destroy_stack(Stack *stack);
void push(Stack *stack, char c);
char pop(Stack *stack);
char peek(Stack *stack);
int is_empty(Stack *stack);

int check_brackets(const char *str);

void clean_input_buffer();
char* read_string();

#endif