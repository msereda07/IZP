#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
int main(int argc, char* argv[]){
    char input[11];
    scanf("%10s",input);
    if(argc==2){
        if(!strcmp(argv[1], "tolower")){
            for(int i=0;i<strlen(input);i++){
                if(input[i]>='A' && input[i]<='Z'){
                    input[i]+=32;
                }
                printf("%c",input[i]);
            }
        }
        if(!strcmp(argv[1], "notalnum")){
            for(int i=0;i<strlen(input);i++){
                if(!isalnum(input[i])&&!ISalpha(input[i])){
                    printf("%c",input[i]);
                }
            }
        }
        if(!strcmp(argv[1], "palindrom")){
            for(int i=0;i<strlen(input);i++){
                if(input[i]!=input[strlen(input)-i-1]){
                    printf("%s neni palindrom",input);
                    return 0;
                }
            }
            printf("%s je palindrom",input);
        }
        printf("\n");
    }
}