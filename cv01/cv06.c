#include<stdio.h>
#include<math.h>
int main(){
    float x,s;
    while(1){
        scanf("%f",&x);
        if(x==0){
            break;
        }else{
            s+=x;
        }
    }
    printf("summ = %f",s);
    return 0;
}