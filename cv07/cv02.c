#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Svektor //deklarujeme datovy typ pro strukturu
{ //jmenem "Smnozina" se dvema polozkami
int delka; //pocet polozek
int* pole; //dynamicky alokovane pole
} vektor;

vektor* alokujVektor(int delka){
    vektor* M = malloc(sizeof(vektor));
    if (M != NULL) {
        M->delka = delka; 
        M->pole = malloc(delka * sizeof(int)); 
        if (M->pole == NULL) { 
            free(M); 
            return NULL; 
        }
    }
    return M; 
}
void nactiVektor(vektor* A){
    for (int i = 0; i < A->delka; i++) {
        //printf("Prvek %i: ", i + 1);
        scanf("%i", &A->pole[i]);
    }
}
void vypisVektor(vektor* A){
    for(int i = 0; i < A->delka; i++) {
        printf("%i ", A->pole[i]);
    }
    printf("\n");
}
bool jeMnozina(vektor* A){
    for(int i = 0; i < A->delka; i++) {
        for(int j = i + 1; j < A->delka; j++) {
            if (A->pole[i] == A->pole[j]) {
                return false; 
            }
        }
    }
    return true;
}
vektor* konkatenace(vektor* A, vektor* B){
    vektor* C = alokujVektor(A->delka + B->delka);
    if (C == NULL) {
        return NULL; 
    }
    for (int i = 0; i < A->delka; i++) {
        C->pole[i] = A->pole[i];
    }
    for (int i = A->delka; i < B->delka + A->delka; i++) {
        C->pole[i] = B->pole[i - A->delka];
    }
    return C; 
}
void uvolniVektor(vektor* A){
    if (A != NULL) {
        free(A->pole); 
        free(A); 
    }
}
vektor* prunik(vektor* A, vektor* B){
    if (A == NULL || B == NULL) {
        return NULL;
    }
    int delkaC = 0;
    for (int i = 0; i < A->delka; i++) {
        for (int j = 0; j < B->delka; j++) {
            if (A->pole[i] == B->pole[j]) {
                delkaC++;
                break; // ne musi hledat dal
            }
        }
    }
    vektor* C = alokujVektor(delkaC);
    if (C == NULL) {
        return NULL;
    }
    int indexC = 0;
    for (int i = 0; i < A->delka; i++) {
        for (int j = 0; j < B->delka; j++) {
            if (A->pole[i] == B->pole[j]) {
                C->pole[indexC] = A->pole[i];
                indexC++;
                break; // ne musi hledat dal
            }
        }
    }
    return C;
}

int main() { // ve VSCode formatovani spravime zkratkou "Shift + Alt + F"
    vektor *A =alokujVektor(4); // alokujeme mnozinu A (a jeji pole)
    vektor *B =alokujVektor(3); // alokujeme mnozinu B (a jeji pole)
    if (A ==NULL ||A->pole ==NULL ||B ==NULL ||B->pole ==NULL) {// osetreni alokace
        printf("Alokace selhala\n"); 
        return 1;
    }
    nactiVektor(A); // do mnoziny A nacitame vstup
    nactiVektor(B); // do mnoziny B nacitame vstup
    printf("Vektor A:\n"); vypisVektor(A); // vypisujeme mnozinu A
    printf("Vektor B:\n"); vypisVektor(B); // vypisujeme mnozinu A

    if (!jeMnozina(A) ||!jeMnozina(B)) { // osetreni vstupu
        printf("Zadane vektory nejsou mnozinami\n"); 
        return 2;
    }

    printf("Zadane vektory jsou mnozinami\n");
    vektor *C =konkatenace(A, B); // C je konkatenaci A a B
    if (C ==NULL ||C->pole ==NULL) { // osetreni alokace
    printf("Alokace konkatenace selhala\n"); return 3;}

    printf("Konkatenace:\n"); vypisVektor(C); // vypisujeme mnozinu C
    uvolniVektor(C); // uvolnujeme mnozinu C
    C = prunik(A, B); // C je prunikem A a B
    if (C ==NULL ||C->pole ==NULL) { // osetreni alokace
    printf("Alokace pruniku selhala\n"); return 4;}

    printf("Prunik:\n"); vypisVektor(C); // vypisujeme mnozinu C
    uvolniVektor(C); uvolniVektor(B); uvolniVektor(A); // uvolnujeme mnoziny
    return 0;
}