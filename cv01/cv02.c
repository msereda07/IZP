#include <stdio.h>
int main(){
    int x;
    scanf("%i", &x);
    if(x>=0){
        printf("%i",x);
    }else if(x<0)
    {
        int y = -1*x;
        printf("%i",y);
    }
}