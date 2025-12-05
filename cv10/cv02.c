#include <stdio.h>

int sekvencniVyhledavani(int delka, int pole[], int cislo)
2 {
3   for(int i = 0; i < delka; i++) //prochazime vsemi prvky pole
4       if (cislo == pole[i]) //pokud najdeme hledany prvek
5           return i; //vratime jeho index
6   return -1; //pokud jsme prvek nenasli vracime -1
7 }
int binarniVyhledavani(int zacatek, int konec, int pole[], int cislo){
    int 
}
int main() //zacatek programu
{
    int d = 20; //prvni hledane cislo
    int e = 60; //druhe hledane cislo
    int f = 70; //treti hledane cislo
    int arr[7] = {10,20,30,50,60,80,90}; //prohledavane pole (serazene)
    //volani hledani pomoci rekurze
    printf("Cislo %i je na indexu %i\n",d, binarniVyhledavani(0,6,arr,d));
    printf("Cislo %i je na indexu %i\n",e, binarniVyhledavani(0,6,arr,e));
    printf("Cislo %i je na indexu %i\n",f, binarniVyhledavani(0,6,arr,f));
    return 0; //konec programu
}