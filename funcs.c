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
    if (stack->top >= 0) {
        return stack->data[stack->top--];
    } else {
        return '\0';
    }
}

char peek(Stack *stack) {
    if (stack->top >= 0) {
        return stack->data[stack->top];
    } else {
        return '\0';
    }
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}

int check_brackets(const char *str) {
    if (str == NULL) {
        return 1;
    }

    Stack stack;
    init_stack(&stack, 16);
    int result = 1;

    for (int i = 0; str[i] != '\0'; i++) {
        char current = str[i];

        if (current == '(' || current == '[' || current == '{' || current == '<') {
            push(&stack, current);
        }
        else if (current == ')' || current == ']' || current == '}' || current == '>') {
            if (is_empty(&stack)) {
                result = 0;
                break;
            }
            char last_open = pop(&stack);
            if ((last_open == '(' && current != ')') || (last_open == '[' && current != ']') ||
                (last_open == '{' && current != '}') || (last_open == '<' && current != '>')) {
                    result = 0;
                    break;
                }
        }
    }
    if (!is_empty(&stack)) {
        result = 0;
    }
    destroy_stack(&stack);
    return result;
}

void clean_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

char* read_string() {
    size_t capacity = 100;
    size_t length = 0;
    char *str = malloc(capacity * sizeof(char));

    if (str == NULL) {
        return NULL;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (length + 1 >= capacity) {
            capacity *= 2;
            char *temp = realloc(str, capacity * sizeof(char));
            if (temp == NULL) {
                free(str);
                return NULL;
            }
            str = temp;
        }
        str[length++] = (char)c;
    }
    str[length] = '\0';
    return str;
}