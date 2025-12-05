#include<stdio.h>
#include<string.h>

#define MAX_NAME_LENGTH 10

typedef struct Sosoba { //struktura "Sosoba"
    char jmeno[MAX_NAME_LENGTH]; //pole znaku "jmeno"
    int vek; //cele cislo "vek"
} osoba; //datovy typ "osoba"
int porovnej(osoba A, osoba B){
    if(strcmp(A.jmeno, B.jmeno) == 0){
        return A.vek - B.vek; //vrati rozdil veku
    }else{
        return strcmp(A.jmeno, B.jmeno);
    }
}
void vymen(osoba* A, osoba* B){
    osoba temp = *A; //pomocna promenna pro vymenu
    *A = *B;
    *B = temp;
}
int nejmensi(int delka, osoba pole[]){
    int idx = 0; //index nejmensi osoby
    for(int i =0; i < delka; i++){ //pro vsechny prvky pole
        if(porovnej(pole[idx], pole[i])>0) //porovnani jmen a veku
            idx = i; //vrati index nejmensi osoby
    }
    return idx;
}
void serad(int delka, osoba pole[]){
    int i, j, mi;
    osoba tmp;
	for (i = 0; i < delka - 1; i++) {
		/* najdeme minimum */
		mi = i;
		for (j = i+1; j < delka; j++) {
			if (porovnej(pole[j], pole[mi]) < 0) {
				mi = j;
            }
        }
		/* vyměníme data[i] a data[mi] */
		tmp = pole[i];
		pole[i] = pole[mi];
		pole[mi] = tmp;
	}
}

void vypis(int delka, osoba pole[]); //deklarace funkce "vypis"

int main() //zacatek programu
{ //neserazene pole sosob
    osoba pole[5] ={{"Bob", 23},{"Cecil", 23},{"Bob", 22},{"Alice", 24},{"Daniela",21}};
    vypis(5, pole); //vypis pole
    // printf("%i\n", porovnej(pole[0], pole[1]));
    if (porovnej(pole[0], pole[1])<0) printf("Ruzna jmena (0,1) OK\n"); //test funkce porovnej
    if (porovnej(pole[0], pole[2])>0) printf("Ruzny vek (0,2) OK\n"); //test funkce porovnej
    vymen(&pole[0], &pole[4]); //vymena dvou osob
    vypis(5, pole); //vypis pole
    if (porovnej(pole[0], pole[4])>0) printf("Vymena osob (0,4) OK\n"); //test funkce vymen
    if (nejmensi(5, pole) ==3) printf("Nejmensi osoba (3) OK\n"); //test funkce nejmensi
    serad(5, pole); //test funkce serad
    vypis(5, pole); //vypis pole
    return 0; //konec programu
}
void vypis(int delka, osoba pole[]) //definice funkce "vypis"
{
    for(int i =0; i < delka; i++) //pro vsechny prvky pole
    printf("(%s %i) ", pole[i].jmeno, pole[i].vek); //vypis jmeno a vek
    printf("\n");
}