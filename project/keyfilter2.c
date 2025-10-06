#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<stdbool.h>
#include<fcntl.h>
#include<unistd.h>

#define BUFFER_SIZE 256

bool compare_chars(char a, char b) {
        if(a>'Z'){
            if(b>'Z') return a == b;
            return a==b+32;
        }else{
            if(b>'Z') return a+32 == b;
            return a==b;
        }
        // printf("YEAH\n");
        return a == b;
    }
void add_unique_match_char(char *Matches, char c) {
    bool isInMatches = false;
    for (size_t k = 0; k < strlen(Matches); k++) {
        if (compare_chars(c, Matches[k])) {
            isInMatches = true;
            break;
        }
    }
    if (!isInMatches) {
        size_t len = strlen(Matches);
        if(c<='Z'){
            Matches[len] = c;
        }else{
            Matches[len] = c-32;
        }
    }
}

size_t findStrShift(char *buffer){
    size_t bbb;
    for (bbb= 0; bbb < strlen(buffer); bbb++) { //find first char
        // printf("CHAR CHECK %zu: %c\n",bbb ,buffer[bbb]);
        if((buffer[bbb] >= 'A' && buffer[bbb] <= 'Z')|| (buffer[bbb] >= 'a' && buffer[bbb] <= 'z')){
            break;
        }else{
            continue;
        }
        /* code */
    }
    return bbb;
}

// int findMatches(char *buffer[], char *key){
//     return 0;
// }
    
int main(int argc, char *argv[])
{
    // printf("%s %s %s\n", argv[1], argv[2], argv[0]);
    // if (argc < 3) {
    //     fprintf(stderr, "Usage: %s <key> <file> \n", argv[0]);
    //     return 1;
    // }
    char buffer[BUFFER_SIZE];
    char Matches[BUFFER_SIZE] = "";
    bool found = false;
    if(argc==1){
        // char buffer[BUFFER_SIZE];
        // char Matches[BUFFER_SIZE] = "";
        // bool found = false;
        while (fgets(buffer, BUFFER_SIZE, stdin)) {
            size_t StrShift = findStrShift(buffer);
            add_unique_match_char(Matches, buffer[StrShift]);

            // printf("fck%s\n",buffer);
        }

    }else if(argc==2){
        // char buffer[BUFFER_SIZE];
        // char Matches[BUFFER_SIZE] = "";
        // bool found = false;
        char key[strlen(argv[1])];
        strcpy(key, argv[1]);

        while (fgets(buffer, BUFFER_SIZE, stdin)) {
            
            bool matchFound = true;
            // findMatches(buffer, key);
            size_t StrShift = findStrShift(buffer);
            for (size_t i = 0; i < strlen(argv[1]); i++) {
                // printf("NAH\n");
                if (!compare_chars(buffer[i+StrShift],argv[1][i])) {
                    matchFound = false;
                    break;
                }
            }
            if(matchFound && buffer[strlen(argv[1])+StrShift+1]=='\n') { //check if end of line
                found=true;
            }else if(matchFound){ // Check if already in Matches
                add_unique_match_char(Matches, buffer[strlen(argv[1])+StrShift]);
            }
                
        }
    }else{
        fprintf(stderr, "Usage: %s <key> [file] \n", argv[0]);
        return 1;
    }
    if (found) {
        for(size_t i=0;i<strlen(argv[1]);i++){
            if(argv[1][i]>='a' && argv[1][i]<='z'){
                argv[1][i]-=32;
            }
            //printf("%c",argv[1][i]);
        }
        fprintf(stdout,"Found: %s\n", argv[1]);
    }
    if (strlen(Matches) > 0) {
        for(size_t i=0;i<strlen(Matches);i++){
            for(size_t j=0;j<strlen(Matches);j++){
                if(Matches[i]<Matches[j]){
                    char tmp = Matches[i];
                    Matches[i] = Matches[j];
                    Matches[j] = tmp;
                }
            }
            
            //printf("%c",Matches[i]);
        }
        fprintf(stdout,"Enable: %s\n", Matches);
    } else if(!found){
        fprintf(stdout,"Not found\n");
    }
}