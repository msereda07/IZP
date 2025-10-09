#include<stdio.h>
#include<string.h>
#include<stdbool.h>

int main(){ 
    char buffer[100];
    //  

    while (fgets(buffer, 100, stdin)!=NULL) {
    // while(scanf("%100[^\n]", buffer) != NULL){
        printf("%s\n", buffer);
    }
}