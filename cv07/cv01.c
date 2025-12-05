#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int* vektorovySoucet(int delka, int arr1[], int arr2[]){
    int* vysledek = malloc(delka * sizeof(int));
    for(int i = 0; i < delka; i++){
        vysledek[i] = arr1[i] + arr2[i];
    }
    return vysledek;
}
int* skalarniSoucin(int delka, int arr1[], int arr2[]){
    int* soucin = malloc(sizeof(int));
    *soucin = 0;
    for(int i = 0; i < delka; i++){
        *soucin += arr1[i] * arr2[i];
    }
    return soucin;
}
char* konkatenaceRetezcu(char str1[], char str2[]){
    char* vysledek = malloc((strlen(str1) + strlen(str2) + 1) * sizeof(char));
    if (vysledek != NULL) {
        strcpy(vysledek, str1);
        strcpy(&vysledek[strlen(str1)], str2);
    }
    return vysledek;
}

int main() { // ve VSCode formatovani spravime zkratkou "Shift + Alt + F"
    int arr1[3] = {10, 20, 30}; // prvni pole
    int arr2[3] = {40, 50, 60}; // druhe pole

    char str1[6] = "Hello"; // prvni retezec
    char str2[5] = "Ahoj"; // druhy retezec

    int* arr3 =vektorovySoucet(3, arr1, arr2); // volame funkci soucet

    if (arr3 != NULL) { // pokud alokace uspela
        printf("Soucet: ");
        for (int i = 0; i < 3; i++) // pro vsechny prvky pole
            printf("%i ", arr3[i]) ; // vypisujeme soucty
        printf("\n");
    }

    int* soucin =skalarniSoucin(3, arr1, arr2); // volame funkci
    if (soucin != NULL) printf("Soucin: %i\n", *soucin); // vypisujeme soucin

    char *str3 =konkatenaceRetezcu(str1, str2); // volame funkci
    if (str3 != NULL) printf("Konkatenace: %s\n", str3); // vypisujeme konkatenaci
    if (arr3!= NULL) free(arr3); // uvolnujeme soucet
    if (soucin != NULL) free(soucin); // uvolnujeme soucin
    if (str3!= NULL) free(str3); // uvolnujeme konkatenaci
    return 0;// konec programu
}