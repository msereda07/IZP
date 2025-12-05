#include<stdio.h>

int rekurzeFibonacci(int n){
    if(n <= 1){
        return n;
    }else{
        return rekurzeFibonacci(n - 1) + rekurzeFibonacci(n - 2);
    }
}

int cyklusFibonacci(int n){
    if(n <= 1){
        return n;
    }else{
        int a = 0;
        int b = 1;
        for(int i = 2; i <= n; i++){
            int temp = a + b;
            a = b;
            b = temp;
        }
        return b;
    }
}
int main() //zacatek programu
{
    int a = 5; //paty clen
    int b = 10; //desaty clen
    int c = 15; //patnacty clen
    //volani vypoctu pomoci rekurze
    printf("Rekurze f(%2i) = %3i\n", a, rekurzeFibonacci(a));
    printf("Rekurze f(%2i) = %3i\n", b, rekurzeFibonacci(b));
    printf("Rekurze f(%2i) = %3i\n", c, rekurzeFibonacci(c));
    //volani vypoctu pomoci cyklu
    printf("Cyklus f(%2i) = %3i\n", a, cyklusFibonacci(a));
    printf("Cyklus f(%2i) = %3i\n", b, cyklusFibonacci(b));
    printf("Cyklus f(%2i) = %3i\n", c, cyklusFibonacci(c));
}