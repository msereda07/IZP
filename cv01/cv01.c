#include <stdio.h>
int main(){
    int x;
    scanf("%i", &x);
    x>=0 && x<10 ? printf("Cislo %i v rozsahu je\n", x):printf("Cislo %i v rozsahu neni\n",x);
    x%2==1 ? printf("liche\n"):printf("sude\n");
}