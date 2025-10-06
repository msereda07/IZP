#include<stdio.h>
int main(){
    char inp[2];
    scanf("%c %c",&inp[0],&inp[1]);
    if(inp[0] >= '0' && inp[0] <= '9'){
        printf("Prvni znak je cislice\n");
    }
    if(inp[1] < 'A' || (inp[1] > 'Z' && inp[1] < 'a') || inp[1] > 'z'){
        printf("Druhy znak neni pismeno\n");
    }
    for(int i = 0;i<=1;i++){
        if(inp[i]<'0'||(inp[i]>'9' && inp[i] < 'A') || (inp[i] > 'Z' && inp[i] < 'a') || inp[i] > 'z'){
            printf("Alespon jeden znak neni ani cislice ani pismeno\n");
            break;
        }
    }
    if(inp[0] >= 'A' && inp[0] <= 'Z'|| inp[0] >= 'a' && inp[0] <= 'z'){   
        if(inp[1] >= 'A' && inp[1] <= 'Z'|| inp[1] >= 'a' && inp[1] <= 'z'){ 
            if(inp[0]<='Z'&&inp[1]<='Z'||inp[0]>'Z'&&inp[1]>'Z'){
                if(inp[0]==inp[1]){
                    printf("Oba znaky jsou stejne pismeno, bez ohledu na velikost\n");
                }
            }else if(inp[0]<='Z'){
                if(inp[0]+32==inp[1]){
                    printf("Oba znaky jsou stejne pismeno, bez ohledu na velikost\n");
                }
            }else{
                if(inp[0]-32==inp[1]){
                    printf("Oba znaky jsou stejne pismeno, bez ohledu na velikost\n");
                }
            }
        }
    }
}