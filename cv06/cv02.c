#include <stdio.h>

void obratVektor(int velikost, int pole[]){
    for (int i = 0; i < velikost/2; i++) 
    {
        int tmp;
        tmp = pole[i];
        pole[i] = pole[velikost - 1 - i];
        pole[velikost - 1 - i] = tmp;
    }
}
void transponujMatici(int velikost, int matice[][velikost]){
    for (int i = 0; i < velikost; i++) 
    {
        for (int j = i + 1; j < velikost; j++) 
        {
            int tmp = matice[i][j];
            matice[i][j] = matice[j][i];
            matice[j][i] = tmp;
        }
    }
}


void vypisNadVedlejsi(int velikost, int matice[][velikost]){
    for (int i = 0; i < velikost-1; i++) 
    {
        for (int j = 0; j < velikost-1-i; j++) 
        {
            printf("%i ", matice[i][j]);
            
        }
        printf("\n");
    }
}
int main() //zacatek programu
{
int vektor[5] = {1,2,3,4,5}; //jedno -rozmerne pole
    obratVektor(5,vektor); //volame funkci
    for (int i = 0; i < 5; i++) //pro vsechny prvky pole
        printf("%i ", vektor[i]); //vypis prvek pole
    printf("\n"); //vypis konec radku
    
    printf("\n");

    int matice[3][3] = {{1,2,3},{4,5,6},{7,8,9}}; //dvou -rozmerne pole
    vypisNadVedlejsi(3,matice);
    printf("\n");
    transponujMatici(3,matice); //volame funkci

    for (int i = 0; i < 3; i++) //pro kazdy radek
    {
        for (int j = 0; j < 3; j++) //pro kazdy sloupec
            printf("%i ", matice[i][j]); //vypis prvek pole
        printf("\n"); //vypis konec radku
    }

    
    return 0; //konec programu
}