#include <stdio.h>
int main(){
    int a,b,c;
    scanf("%i %i %i", &a,&b,&c);
    if(a>b){
        if(a>c){
            printf("A max: %i",a);
        }else{
            printf("C max: %i",c);
        }
    }else{
        if(b>c){
            printf("B max: %i",b);
        }else{
            printf("C max: %i",c);
        }
    }

    // if(x>=0){
    //     printf("%i",x);
    // }else if(x<0)
    // {
    //     int y = -1*x;
    //     printf("%i",y);
    // }
}