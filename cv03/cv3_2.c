#include<stdio.h>
#include <string.h>
int main(){
    char x[101];
    scanf("%100s",x);
    int Cap =0;
    int Low =0;
    printf("Retezec ");
    for(int i =0;i<strlen(x);i++){
        if(x[i] >= 'A' && x[i] <= 'Z'){
            Cap++;
        }else if(x[i] >= 'a' && x[i] <= 'z'){
            Low++;
        }else{
            x[i]='-';
        }
        printf("%c",x[i]);
    }
    printf("obsahuje %i malych a %i velkych pismen",Low,Cap);
}