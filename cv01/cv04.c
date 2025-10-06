#include<stdio.h>
#include<math.h>
int main(){
    float a,b,c,x1,x2 = 0;
    scanf("%f %f %f", &a,&b,&c);
    float D = b*b-4*a*c;
    if(a!=0 && D>=0){
        x1=((-b+sqrt(D))/(2*a));
        x2=((-b-sqrt(D))/(2*a));
        printf("x1 = %f, x2 = %f",x1,x2);
    }else{
        printf("000000");
    }
    return 0;
}