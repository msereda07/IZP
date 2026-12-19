
typedef enum {
    Number,
    Identifier,
    BinaryOp,
    LeftParen,
    RightParen,
    EndOfInput,
    Let
} TokenType;


typedef struct {
    TokenType type;
    char *value; // only valid if type is TOKEN_NUMBER
} Token;


Token *tokenize(char *input) {
    Token *tokens = malloc(sizeof(Token) * 100); // Allocate space for 100 tokens
    int tokenCount = 0;
    char *current = input;

    while (*current != '\0') {
        while (isspace(*current)) {
            current++; // Skip whitespace
        }

        if (isdigit(*current)) {
            char *start = current;
            while (isdigit(*current)) {
                current++;
            }
            size_t length = current - start;
            char *numberStr = malloc(length + 1);
            strncpy(numberStr, start, length);
            numberStr[length] = '\0';

            tokens[tokenCount].type = Number;
            tokens[tokenCount].value = numberStr;
            tokenCount++;
        } else if (isalpha(*current)) {
            char *start = current;
            while (isalnum(*current)) {
                current++;
            }
            size_t length = current - start;
            char *identStr = malloc(length + 1);
            strncpy(identStr, start, length);
            identStr[length] = '\0';

            if (strcmp(identStr, "let") == 0) {
                tokens[tokenCount].type = Let;
                free(identStr);
                tokens[tokenCount].value = NULL;
            } else {
                tokens[tokenCount].type = Identifier;
                tokens[tokenCount].value = identStr;
            }
            tokenCount++;
        } else {
            for(int i = 0; i < 6; i++) {
                if (*current == "+-*/=" [i]) {
                    tokens[tokenCount].type = BinaryOp;
                    tokens[tokenCount].value = malloc(sizeof(char) * 2);
                    tokens[tokenCount].value[0] = current[0];
                    tokens[tokenCount].value[1] = '\0';
                    tokenCount++;
                    current++;
                    break;
                }
            }
        }
    }

    tokens[tokenCount].type = EndOfInput;
    tokens[tokenCount].value = NULL;

    return tokens;
}
