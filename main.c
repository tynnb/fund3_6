#include "funcs.h"

int main() {
    char *input = NULL;
    
    while (1) {
        printf("Enter a string to test: ");
        
        StatusCode read_status = read_string(&input);
        if (read_status != SUCCESS) {
            printf("Error reading line: %d\n", read_status);
            return 1;
        }
        
        if (strlen(input) == 0) {
            free(input);
            break;
        }
        
        int result;
        StatusCode check_status = check_brackets(input, &result);
        
        if (check_status == SUCCESS) {
            if (result == 1) {
                printf("Result: Correct\n");
            }
            else {
                printf("Result: Incorrect\n");
            }
        }
        else {
            printf("Parentheses check error: %d\n", check_status);
        }
        
        free(input);
        input = NULL;
        printf("\n");
    }    
    return SUCCESS;
}