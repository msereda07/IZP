#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<stdbool.h>
#include<fcntl.h>
#include<unistd.h>

#define BUFFER_SIZE 256

void add_unique_match_char(char *Matches, char c) {
    bool isInMatches = false;
    for (size_t k = 0; k < strlen(Matches); k++) {
        if (c == Matches[k]) {
            isInMatches = true;
            break;
        }
    }
    if (!isInMatches) {
        size_t len = strlen(Matches);
        Matches[len] = c;
        Matches[len+1] = '\0';
    }
}
bool compare_chars(char a, char b) {
    if(a>'Z'){
        if(b>'Z') return a == b;
        return a==b+32;
    }else{
        if(b>'Z') return a+32 == b;
        return a==b;
    }
        printf("YEAH\n");
    return a == b;
}

int main(int argc, char *argv[])
{
    // printf("%s %s %s\n", argv[1], argv[2], argv[0]);
    // if (argc < 3) {
    //     fprintf(stderr, "Usage: %s <key> <file> \n", argv[0]);
    //     return 1;
    // }
    if(argc==2){
        char buffer[BUFFER_SIZE];
        char Matches[BUFFER_SIZE] = "";
        bool found = false;
        while (fgets(buffer, BUFFER_SIZE, stdin)) {
            printf("Read line: %s\n", buffer);
            printf("buffersize: %zu\n", strlen(buffer));
            printf("Key size: %zu\n", strlen(argv[1]));
            // Remove newline character if present
            buffer[strcspn(buffer, "\n")] = 0;
            if (strstr(buffer, argv[1])) {
                found = true;
            }
            // Collect unique characters from the line that match any in argv[1]
            bool match_found = true;
            size_t bbb;
            for (bbb= 0; bbb < strlen(buffer); bbb++) //find first char
            {
                if((buffer[bbb] >= 'A' && buffer[bbb] <= 'Z')|| (buffer[bbb] >= 'a' && buffer[bbb] <= 'z')){
                    break;
                }else{
                    continue;
                }
                /* code */
            }
            
            
            for (size_t i = 0; i < strlen(argv[1]); i++) {
                // for (size_t j = 0; j < strlen(argv[1]); j++) {
                    // printf("Comparing: %c and %c\n", buffer[i+bbb], argv[1][i]);
                    if (!compare_chars(buffer[i+bbb],argv[1][i])) {
                        // printf("NAH\n");
                        match_found = false;
                        break;
                        // Check if already in Matches
                    }

                    // }
            }
            printf("CHAR: %c\n", buffer[strlen(argv[1])+bbb]);
            if(match_found && buffer[strlen(argv[1])+bbb]=='\n') printf("YEAH\n");
            // printf("Match found: %d\n", match_found);
            if(match_found){
                add_unique_match_char(Matches, buffer[strlen(argv[1])+bbb]);
            }
                
        }
        if (found) {
            printf("Found: %s\n", argv[1]);
        }
        if (strlen(Matches) > 0) {
            printf("Enable: %s\n", Matches);
        } else {
            printf("Not found\n");
        }
    }
}