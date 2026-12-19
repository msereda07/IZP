# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <ctype.h>
# include "Lexer.h"

int main(){
    char *input = NULL;
    size_t len = 0;
    ssize_t read;
    
    read = getline(&input, &len, stdin);
    
    if (read == -1) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }
    
    // Remove trailing newline if present
    if (input[read - 1] == '\n') {
        input[read - 1] = '\0';
    }
    
    Token *tokens = tokenize(input);
    // Process tokens here
    for (size_t i = 0; tokens[i].type != EndOfInput; i++) {
        switch (tokens[i].type) {
            case Number:
                printf("Number: %s\n", tokens[i].value);
                free(tokens[i].value);
                break;
            case Identifier:
                printf("Identifier: %s\n", tokens[i].value);
                free(tokens[i].value);
                break;
            case BinaryOp:
                printf("Binary Operator: %c\n", (char)tokens[i].value);
                break;
            case LeftParen:
                printf("Left Parenthesis\n");
                break;
            case RightParen:
                printf("Right Parenthesis\n");
                break;
            case Let:
                printf("Let Keyword\n");
                break;
            default:
                break;
        }
    }
    free(tokens);

    free(input);
    return 0;
}