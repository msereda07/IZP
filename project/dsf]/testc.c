#include<stdio.h>
#include<string.h>
#include<stdbool.h>

int main(){ 
    char str1[100];
    scanf("%100[^\n]\n", str1); 
    printf("Read line: %s\n", str1);
}