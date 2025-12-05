#include <stdio.h> //vstup a vystup
#include <stdlib.h> //dynamicka alokace pameti
#include <stdbool.h> //pravdivostni hodnoty
int main() //zacatek programu
{
    int* pole = malloc(3 * sizeof(int)); //alokujeme pole tri cisel
    if (pole == NULL) //kontrola alokace
    {
        printf("Chyba alokace pameti\n"); //vypis chyby
        return 1; //navratova hodnota pri chybe
    }

    FILE* soubor = fopen("input.txt", "r"); //otevirame vstupni soubor
    if (soubor == NULL) //kontrola otevreni souboru
    {
        printf("Chyba pri otevirani souboru\n"); //vypis chyby
        free(pole); //uvolnujeme pamet
        return 1; //navratova hodnota pri chybe
    }
    for(int i = 0; i < 3; i++) //pro vsechny prvky pole
        fscanf(soubor, "%i", &pole[i]); //nacitame vstup
    bool rostouci = true ; //posloupnost je rostouci
    for(int i = 0; i < 2; i++) //pro vsechny prvky pole
        if (! (pole[i] < pole[i+1])) //pokud dalsi neni vetsi
            rostouci = false ; //posloupnost neni rostouci
    if (rostouci) //pokud jsme nenasli problem
        printf("JE rostouci\n"); //posloupnost JE rostouci
    else //jinak
        printf("NENI rostouci\n"); //posloupnost NENI rostouci
    fclose(soubor); //uzavirame soubor
    free(pole); //uvolnujeme pamet
    return 0; //konec programu
}