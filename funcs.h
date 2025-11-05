#ifndef FUNCS
#define FUNCS

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    SUCCESS = 0,
    ERROR_NULL_POINTER,
    ERROR_MEMORY_ALLOCATION,
    ERROR_INVALID_PARAMETER
} StatusCode;

typedef struct {
    char *data;
    int top;
    int capacity;
} Stack;

StatusCode init_stack(Stack *stack, int capacity);
void destroy_stack(Stack *stack);
StatusCode push(Stack *stack, char c);
char pop(Stack *stack);
char peek(Stack *stack);
int is_empty(Stack *stack);

StatusCode check_brackets(const char *str, int *result);

void clean_input_buffer();
StatusCode read_string(char **result);

#endif