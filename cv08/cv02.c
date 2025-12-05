#include <stdio.h>
#include <stdlib.h>

typedef struct Svektor //deklarujeme datovy typ pro strukturu
{ //jmenem "Svektor" se dvema polozkami
    int delka; //pocet polozek
    int* pole; //dynamicky alokovane pole
} vektor; //jmeno tohoto typu je "vektor"

void vypisVektor(vektor* A){
    printf("Vektor: ");
    if (A == NULL || A->pole == NULL || A->delka == 0) {
        printf("\n");
        return;
    }
    for (int i = 0; i < A->delka; i++) {
        printf("%i ", A->pole[i]);
    }
    printf("\n");
}
void pridejPosledni(vektor* A, int cislo){
    if (A == NULL) {
        return;
    }
    int* novePole = realloc(A->pole, (A->delka + 1) * sizeof(int));
    if (novePole == NULL) {
        return;
    }
    A->pole = novePole;
    A->pole[A->delka] = cislo;
    A->delka++;
}
void odeberPosledni(vektor* A){
    if (A == NULL || A->pole == NULL || A->delka == 0) {
        return;
    }
    A->delka--;
    int* novePole = realloc(A->pole, (A->delka) * sizeof(int));
    if (novePole == NULL && A->delka > 0) {
        return;
    }
    A->pole = novePole;
}
void odeberVsechny(vektor* A){
    if (A == NULL) {
        return;
    }
    free(A->pole);
    A->pole = NULL;
    A->delka = 0;
}
void pridejPrvni(vektor* A, int cislo){
    if (A == NULL) {
        return;
    }
    int* novePole = realloc(A->pole, (A->delka + 1) * sizeof(int));
    if (novePole == NULL) {
        return;
    }
    A->pole = novePole;
    for (int i = A->delka; i > 0; i--) {
        A->pole[i] = A->pole[i - 1];
    }
    A->pole[0] = cislo;
    A->delka++;
}
void odeberIndex(vektor* A, int index){
    if (A == NULL || A->pole == NULL || A->delka == 0 || index < 0 || index >= A->delka) {
        return;
    }
    for (int i = index; i < A->delka - 1; i++) {
        A->pole[i] = A->pole[i + 1];
    }
    A->delka--;
    int* novePole = realloc(A->pole, (A->delka) * sizeof(int));
    if (novePole == NULL && A->delka > 0) {
        return;
    }
    A->pole = novePole;
}

int main() //zacatek programu
{ //"A" je automaticky alokovany vektor obsahujici dynamicky alokovane pole
    vektor A = {0, NULL}; vypisVektor(&A); //vytvarime vektor
    pridejPosledni(&A, 10); vypisVektor(&A); //pridavame posledni prvek
    pridejPosledni(&A, 20); vypisVektor(&A); //pridavame posledni prvek
    pridejPosledni(&A, 30); vypisVektor(&A); //pridavame posledni prvek
    odeberPosledni(&A); vypisVektor(&A); //odebirame posledni prvek
    odeberVsechny(&A); vypisVektor(&A); //odebirame vsechny prvky
    odeberPosledni(&A); vypisVektor(&A); //odebirame neexistujici prvek
    pridejPrvni(&A, 40); vypisVektor(&A); //pridavame prvni prvek
    pridejPrvni(&A, 50); vypisVektor(&A); //pridavame prvni prvek
    pridejPrvni(&A, 60); vypisVektor(&A); //pridavame prvni prvek
    odeberIndex(&A, -1); vypisVektor(&A); //odebirame neexistujici prvek
    odeberIndex(&A, 3); vypisVektor(&A); //odebirame neexistujici prvek
    odeberIndex(&A, 1); vypisVektor(&A); //odebirame konkretni prvek
    odeberVsechny(&A); vypisVektor(&A); //odebirame vsechny prvky
    return 0; //konec programu
}