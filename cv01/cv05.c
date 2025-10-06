#include<stdio.h>
#include<math.h>
int main(){
    int x;
    scanf("%i",&x);
    while(x>0){
        printf("%i /2 = %i zb %i\n",x,x/2,x%2);
        x=x/2;
    }
    return 0;
}