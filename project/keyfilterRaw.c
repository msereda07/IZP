#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<stdbool.h>
#include<fcntl.h>
#include<unistd.h>

#define BUFFER_SIZE 100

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

int main(int argc, char *argv[])
{
    char buffer[BUFFER_SIZE];
    char Matches[BUFFER_SIZE] = "";
    bool found = false;
    bool newWord = true;
    char firstMatch[BUFFER_SIZE];
    bool singleMatch=true;
    while(scanf("%100[^\n]\n", buffer) == 1){
        if(argc==1){
            for (size_t i = 0; i < strlen(buffer); i++) {
                if(newWord){
                    newWord=false;
                    add_unique_match_char(Matches, buffer[i]);
                }else if(buffer[i]== 92 && buffer[i+1]=='n'){
                    i++;
                    newWord=true;
                }else if(buffer[i]== EOF){
                    break;
                }
            }
        }else if(argc==2){
            for (size_t i = 0; i < strlen(buffer); i++) {
                // printf("CHAR CHECK %zu: %c\n",i ,buffer[i]);
                if(newWord){
                    bool matchFound = true;
                    //size_t StrShift = findStrShift(buffer);
                    for (size_t j = 0; j < strlen(argv[1]); j++) {
                        if (!compare_chars(buffer[i+j],argv[1][j])) {
                            matchFound = false;
                            break;
                        }
                    }
                    if(matchFound && buffer[i+strlen(argv[1])]==92 && buffer[i+strlen(argv[1])+1]=='n') {
                        found=true;
                    }else if(matchFound){
                        
                        if(singleMatch){
                            for (size_t j = 0; j < strlen(argv[1]); j++) {
                                firstMatch[j]=argv[1][j];
                            }
                            for(size_t j=0;buffer[i+j+strlen(argv[1])]!=92 && buffer[i+j+strlen(argv[1])+1]!='n';j++){
                                firstMatch[strlen(argv[1])+j]=buffer[i+j+strlen(argv[1])];
                            }
                            singleMatch=false;
                        }
                        // printf("si%s",singleMatch);
                        add_unique_match_char(Matches, buffer[i+strlen(argv[1])]);
                    }
                    // printf("fck%s\n",buffer);
                    newWord=false;
                    // add_unique_match_char(Matches, buffer[i]);
                }else if(buffer[i]== 92 && buffer[i+1]=='n'){
                    i++;
                    newWord=true;
                }else if(buffer[i]== EOF){
                    break;
                }}}
       
    
    if (found) {
        for(size_t i=0;i<strlen(argv[1]);i++){
            if(argv[1][i]>='a' && argv[1][i]<='z'){
                argv[1][i]-=32;
            }
            //printf("%c",argv[1][i]);
        }
        fprintf(stdout,"Found: %s%cn", argv[1], 92);
    }
    if (strlen(Matches) > 0) {
        if(strlen(Matches)==1 && !found){
            fprintf(stdout,"Found: ");
            for(size_t i=0;i<strlen(firstMatch);i++){
                if(firstMatch[i]>='a' && firstMatch[i]<='z'){
                    firstMatch[i]-=32;
                }
                fprintf(stdout,"%c", firstMatch[i]);
            }
            fprintf(stdout,"%cn",92);
        }else{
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
        fprintf(stdout,"Enable: %s%cn", Matches, 92);
    }
    } else if(!found){
        fprintf(stdout,"Not found%cn",92);
    }
    }
}
