#include<stdio.h>
#include<string.h>
int main(){
    char str[] = "dddsddsafdddddddddd";
    // scanf("%s",&str)
    
    for(int i = 0;i<strlen(str);i++){
            int t=1;
            while(i-t>=0 && i+t<=strlen(str) && str[i-t]==str[i+t]){
                for(int j = i-t;j<=i+t;j++){
                    printf("%c",str[j]);
                }
                printf("\n");
                t++;
            }
            while(i-t>=0 && i+t<=strlen(str) && str[i-t]==str[i+t-1]){
                for(int j = i-t;j<=i+t-1;j++){
                    printf("%c",str[j]);
                }
                printf("\n");
                t++;
            }
        
    }
}