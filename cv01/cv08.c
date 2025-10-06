#include<stdio.h>
#include<math.h>
int main(){
    int x,y;
    scanf("%i %i",&x,&y);
    if(x>y){
        for(;y<=x;y++){
            printf("%i ",y);
        }
    }else if (x<y){
        for(;x<=y;x++){
            printf("%i ",x);
        }
    }else{
        printf("%i",x);
    }
    return 0;
}