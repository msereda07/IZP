/**
 * @file keyfilter3.c
 * @brief A program to filter contacts based on a key.
 * 
 * This program reads a list of names from standard input and filters them
 * based on a command-line argument.
 * - If no argument is provided, it prints the first letter of each name.
 * - If an argument is provided, it searches for names that start with that key.
 *   - If an exact match is found, it prints "Found: [MATCH]".
 *   - If partial matches are found, it prints "Enable: [CHARS]", where [CHARS]
 *     is a sorted list of unique characters that follow the key in the matched names.
 *   - If only one partial match is found, it prints the full match.
 *   - If no matches are found, it prints "Not found".
 */
#include <stdio.h>
#include <string.h>
#include <strings.h> // For strncasecmp
#include <stdbool.h>
#include <ctype.h> // For toupper

#define BUFFER_SIZE 101 // 100 chars + null terminator

// Adds a character to a string if it's not already present.
void add_unique_char(char *str, char c) {
    c = toupper((unsigned char)c);
    if (strchr(str, c) == NULL) {
        size_t len = strlen(str);
        str[len] = c;
        str[len + 1] = '\0';
    }
}

// Sorts a string alphabetically.
void sort_string(char *str) {
    size_t len = strlen(str);
    for (size_t i = 0; i < len - 1; i++) {
        for (size_t j = i + 1; j < len; j++) {
            if (str[i] > str[j]) {
                char temp = str[i];
                str[i] = str[j];
                str[j] = temp;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    char matches[BUFFER_SIZE] = "";
    char first_match[BUFFER_SIZE] = "";
    bool found = false;

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [KEY]\n", argv[0]);
        return 1;
    }
    
    while ((c = getchar()) != EOF)
    {
        putchar(c); // виводимо символ
        // або, наприклад, перетворюємо великі літери на малі:
        // putchar(tolower(c));
    }

    return 0;
}

    while (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
        // If the buffer is full and doesn't contain a newline, the line is too long.
        // We must consume the rest of the line to avoid processing it in chunks.
        if (strchr(buffer, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }
        
        buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline

        if (strlen(buffer) == 0) continue; // Skip empty lines

        if (argc == 1) {
            add_unique_char(matches, buffer[0]);
        } else { // argc == 2
            const char *key = argv[1];
            size_t key_len = strlen(key);

            if (strncasecmp(buffer, key, key_len) == 0) {
                if (strlen(buffer) == key_len) {
                    found = true;
                    if (strlen(first_match) == 0) {
                       strcpy(first_match, buffer);
                    }
                } else {
                    if (strlen(matches) == 0 && strlen(first_match) == 0) {
                        strcpy(first_match, buffer);
                    }
                    add_unique_char(matches, buffer[key_len]);
                }
            }
        }
    }

    if (found) {
        printf("Found: %s\n", first_match);
    } else if (strlen(matches) == 1) {
        printf("Found: %s\n", first_match);
        // Clear matches so it's not processed again
        matches[0] = '\0';
    }


    if (strlen(matches) > 0) {
        sort_string(matches);
        printf("Enable: %s\n", matches);
    } else if (!found) {
        printf("Not found\n");
    }

    return 0;
}
