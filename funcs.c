#include "funcs.h"

StatusCode init_stack(Stack *stack, int capacity) {
    if (stack == NULL) {
        return ERROR_NULL_POINTER;
    }
    if (capacity <= 0) {
        return ERROR_INVALID_PARAMETER;
    }
    stack->data = (char *)malloc(capacity * sizeof(char));
    if (stack->data == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    stack->top = -1;
    stack->capacity = capacity;
    return SUCCESS;
}

void destroy_stack(Stack *stack) {
    if (stack->data != NULL) {
        free(stack->data);
        stack->data = NULL;
    }
}

StatusCode push(Stack *stack, char c) {
    if (stack == NULL) {
        return ERROR_NULL_POINTER;
    }
    if (stack->top + 1 >= stack->capacity) {
        stack->capacity *= 2;
        char *temp = realloc(stack->data, stack->capacity * sizeof(char));
        if (temp == NULL) {
            return ERROR_MEMORY_ALLOCATION;
        }
        stack->data = temp;
    }
    stack->data[++stack->top] = c;
    return SUCCESS;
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

StatusCode check_brackets(const char *str, int *result) {
    if (str == NULL || result == NULL) {
        return ERROR_NULL_POINTER;
    }
    
    Stack stack;
    StatusCode status = init_stack(&stack, 16);
    if (status != SUCCESS) {
        return status;
    }
    
    *result = 1;
    
    for (int i = 0; str[i] != '\0'; i++) {
        char current = str[i];
        
        if (current == '(' || current == '[' || current == '{' || current == '<') {
            status = push(&stack, current);
            if (status != SUCCESS) {
                destroy_stack(&stack);
                return status;
            }
        }
        else if (current == ')' || current == ']' || current == '}' || current == '>') {
            if (is_empty(&stack)) {
                *result = 0;
                break;
            }
            char last_open = pop(&stack);
            if ((last_open == '(' && current != ')') || (last_open == '[' && current != ']') ||
                (last_open == '{' && current != '}') || (last_open == '<' && current != '>')) {
                *result = 0;
                break;
            }
        }
    }
    if (!is_empty(&stack)) {
        *result = 0;
    }
    destroy_stack(&stack);
    return SUCCESS;
}

void clean_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

StatusCode read_string(char **result) {
    if (result == NULL) {
        return ERROR_NULL_POINTER;
    }
    size_t capacity = 100;
    size_t length = 0;
    char *str = malloc(capacity * sizeof(char));
    if (str == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (length + 1 >= capacity) {
            capacity *= 2;
            char *temp = realloc(str, capacity * sizeof(char));
            if (temp == NULL) {
                free(str);
                return ERROR_MEMORY_ALLOCATION;
            }
            str = temp;
        }
        str[length++] = (char)c;
    }
    str[length] = '\0';
    *result = str;
    return SUCCESS;
}