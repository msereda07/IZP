
#include <stdio.h>
#include <string.h>
char* najdiPrvniVelke(char str[]){
    for (int i=0; i<strlen(str); i++) 
    {
        if (str[i]>='A' && str[i]<='Z') 
        return &str[i];
    }
    return NULL; 
}
char* najdiPosledniVelke(char str[]){
    // char* posledni = NULL;
    for (int i=strlen(str)-1; i>=0; i--) 
    {
    if (str[i]>='A' && str[i]<='Z') 
        return &str[i];
    }
    return NULL; 
}
void vymenZnaky(char* a, char* b){
    char tmp = *a;
    *a = *b;
    *b = tmp;
}
int main() //zacatek programu
{
    char arr[101]; //vytvarime si pole znaku
    scanf("%100s", arr); //ze vstupu nacitame reteze9
    char* prvni = najdiPrvniVelke(arr); //hledame prvni velke
    char* posledni = najdiPosledniVelke(arr); //hledame posledni velke
    if (prvni!=NULL && posledni!=NULL) //pokud jsme je nasli
       vymenZnaky (prvni, posledni); //velka pismena spolu vymenime
    printf("%s\n", arr); //vypisujeme upraveny retezec
    return 0; //konec programu
 }