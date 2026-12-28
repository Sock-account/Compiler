#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum {
    INT,
    KEYWORD,
    SEPARATOR,

} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

void print_token(Token token) {
    for (int i = 0; token.value[i] != '\0'; i++){
        printf("%c", token.value[i]);
    }
    printf("\n");
    if (token.type == INT) {
        printf("TOKEN TYPE: INT\n");
    }
    if (token.type == KEYWORD) {
        printf("TOKEN TYPE: KEYWORD\n");
    }
    if (token.type == SEPARATOR) {
        printf("TOKEN TYPE: SEPARATOR\n");
    }
}

// Reads the digits starting at *current_index and moves *current_index
// past the end of the number, so the lexer continues after it.
Token generate_number(char *current, int *current_index) {
    Token token;
    token.type = INT;
    int start = *current_index;
    while (isdigit(current[*current_index])) {
        (*current_index)++;
    }
    int length = *current_index - start;
    token.value = malloc(length + 1);
    memcpy(token.value, &current[start], length);
    token.value[length] = '\0';
    return token;
}

// Reads the letters starting at *current_index and moves *current_index
// past the end of the word. Returns NULL if the word isn't a known keyword.
Token *generate_keyword(char *current, int *current_index) {
    int start = *current_index;
    while (isalpha(current[*current_index])) {
        (*current_index)++;
    }
    int length = *current_index - start;
    char *keyword = malloc(length + 1);
    memcpy(keyword, &current[start], length);
    keyword[length] = '\0';

    if (strcmp(keyword, "exit") == 0) {
        printf("TYPE EXIT\n");
        Token *token = malloc(sizeof(Token));
        token->type = KEYWORD;
        token->value = "EXIT";
        free(keyword);
        return token;
    }
    printf("UNKNOWN WORD: %s\n", keyword);
    free(keyword);
    return NULL;
}

void lexer(FILE *file) {
    if (file == NULL) {
        printf("Error reading file\n");
        return;
    }
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *buffer = malloc(length + 1);  // +1 for the '\0' at the end
    size_t bytes_read = fread(buffer, 1, length, file);
    fclose(file);
    buffer[bytes_read] = '\0';
    char *current = buffer;
    int current_index = 0;

    while (current[current_index] != '\0') {
        //printf("curr: %c\n", current[current_index]);
        if (current[current_index] == ';') {
            printf("FOUND SEMICOLON\n");
        }else if (current[current_index] == '(') {
            printf("FOUND OPEN PAREN\n");
        }else if (current[current_index] == ')') {
            printf("FOUND CLOSE PAREN\n");
        }else if (isdigit(current[current_index])) {
            Token test_token = generate_number(current, &current_index);
            printf("TEST TOKEN VALUE: %s\n", test_token.value);
            print_token(test_token);
            free(test_token.value);
            continue;  // generate_number already moved past the number
        }else if (isalpha(current[current_index])) {
            Token *token_keyword = generate_keyword(current, &current_index);
            if (token_keyword != NULL) {
                print_token(*token_keyword);
                free(token_keyword);
            }
            continue;  // generate_keyword already moved past the word
        }
        current_index++;
    }
    free(buffer);
}

int main(int argc, char *argv[]) {
    // Usage: ./Compiler path/to/file   (defaults to test.txt)
    const char *path = "test.txt";
    if (argc > 1) {
        path = argv[1];
    }
    FILE *file = fopen(path, "r");
    lexer(file);
    return 0;
}