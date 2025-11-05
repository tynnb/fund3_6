#include "funcs.h"

int main() {
    char *input = NULL;
    
    while (1) {
        printf("Enter a string to test: ");
        
        input = read_string();
        if (input == NULL) {
            printf("Memory allocation error.\n");
            return 1;
        }
        
        if (strlen(input) == 0) {
            free(input);
            break;
        }
        
        printf("String: \"%s\"\n", input);
        
        int result = check_brackets(input);
        if (result == 1) {
            printf("Result: Correct\n");
        }
        else {
            printf("Result: Incorrect\n");
        }
        
        if (input != NULL) {
            free(input);
            input = NULL;
        }
        printf("\n");
    }
    return 0;
}