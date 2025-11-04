#include "funcs.h"

void init_stack(Stack *stack, int capacity) {
    stack->data = (char *)malloc(capacity * sizeof(char));
    stack->top = -1;
    stack->capacity = capacity;
}

void destroy_stack(Stack *stack) {
    if (stack->data != NULL) {
        free(stack->data);
        stack->data = NULL;
    }
}

void push(Stack *stack, char c) {
    if (stack->top + 1 >= stack->capacity) {
        stack->capacity *= 2;
        stack->data = realloc(stack->data, stack->capacity * sizeof(char));
    }
    stack->data[++stack->top] = c;
}

char pop(Stack *stack) {
    return stack->top >= 0 ? stack->data[stack->top--] : '\0';
}

char peek(Stack *stack) {
    return stack->top >= 0 ? stack->data[stack->top] : '\0';
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}