#include "funcs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void test_check_brackets_correct() {
    printf("Testing correct bracket sequences...\n");
    
    int result;
    StatusCode status;
    
    status = check_brackets("", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("()", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("[]", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("{}", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("<>", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("({[]})", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("[{()}]", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("(<>{})", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("(a + b) * [c - d]", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("if (x == 0) { return x; }", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("array[i] = obj{value: <data>};", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    printf("Correct bracket sequences tests passed!\n");
}

void test_check_brackets_incorrect() {
    printf("Testing incorrect bracket sequences...\n");
    
    int result;
    StatusCode status;
    
    status = check_brackets("(", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets(")", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("[", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("]", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("([)]", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("{(})", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("<[>]", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("(]", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("[)", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("{>", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("())", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("((())", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("()[}", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    printf("Incorrect bracket sequences tests passed!\n");
}

void test_check_brackets_mixed_content() {
    printf("Testing mixed content...\n");
    
    int result;
    StatusCode status;
    
    status = check_brackets("Hello World", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("12345 abcde", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("!@#$%^&*", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("a(b)c", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("a[b]c", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("a{b}c", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("a<b>c", &result);
    assert(status == SUCCESS);
    assert(result == 1);
    
    status = check_brackets("a(b]c", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    status = check_brackets("a[b)c", &result);
    assert(status == SUCCESS);
    assert(result == 0);
    
    printf("Mixed content tests passed!\n");
}

void test_check_brackets_error_cases() {
    printf("Testing error cases...\n");
    
    int result;
    StatusCode status;
    
    status = check_brackets(NULL, &result);
    assert(status == ERROR_NULL_POINTER);
    
    char* test_str = "test";
    status = check_brackets(test_str, NULL);
    assert(status == ERROR_NULL_POINTER);
    
    status = check_brackets(NULL, NULL);
    assert(status == ERROR_NULL_POINTER);
    
    printf("Error cases tests passed!\n");
}

void test_stack_operations() {
    printf("Testing stack operations...\n");
    
    Stack stack;
    StatusCode status;
    
    status = init_stack(&stack, 5);
    assert(status == SUCCESS);
    assert(stack.capacity == 5);
    assert(stack.top == -1);
    
    status = push(&stack, '(');
    assert(status == SUCCESS);
    assert(stack.top == 0);
    assert(peek(&stack) == '(');
    
    status = push(&stack, '[');
    assert(status == SUCCESS);
    assert(stack.top == 1);
    assert(peek(&stack) == '[');
    
    char c = pop(&stack);
    assert(c == '[');
    assert(stack.top == 0);
    
    c = pop(&stack);
    assert(c == '(');
    assert(stack.top == -1);
    
    assert(is_empty(&stack) == 1);
    
    c = pop(&stack);
    assert(c == '\0');
    
    c = peek(&stack);
    assert(c == '\0');
    
    destroy_stack(&stack);
    
    printf("Stack operations tests passed!\n");
}

void test_stack_error_cases() {
    printf("Testing stack error cases...\n");
    
    Stack stack;
    StatusCode status;
    
    status = init_stack(NULL, 5);
    assert(status == ERROR_NULL_POINTER);
    
    status = init_stack(&stack, 2);
    assert(status == SUCCESS);
    
    destroy_stack(&stack);
    
    printf("Stack error cases tests passed!\n");
}

void test_read_string() {
    printf("Testing read_string...\n");
    
    StatusCode status;
    
    status = read_string(NULL);
    assert(status == ERROR_NULL_POINTER);
    
    printf("read_string tests passed!\n");
}

int main() {
    printf("Running all bracket checking tests...\n\n");
    
    test_check_brackets_correct();
    test_check_brackets_incorrect();
    test_check_brackets_mixed_content();
    test_check_brackets_error_cases();
    test_stack_operations();
    test_stack_error_cases();
    test_read_string();
    
    printf("\nAll bracket checking tests completed successfully!\n");
    return SUCCESS;
}