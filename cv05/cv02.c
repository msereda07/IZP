#include <stdio.h>


// void vypisPole(int n, int pole[n][n]);
// // void naplnPole(int n, int pole[n][n]);
// void vypisHlavniDiagonalu(int n, int pole[n][n]);
// void vypisVedlejsiDiagonalu(int n, int pole[n][n]);
// void vyhledejCislo(int n, int pole[n][n], int cislo);
void naplnPole(int n, int pole[n][n])
{
    int counter = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            pole[i][j] = counter++;
        }
    }
}
void vypisHlavniDiagonalu(int n, int pole[n][n])
{
    for (int i = 0; i < n; i++)
    {
        printf("%i ", pole[i][i]);
    }
    printf("\n");
}
void vypisVedlejsiDiagonalu(int n, int pole[n][n])
{
    for (int i = 0; i < n; i++)
    {
        printf("%i ", pole[i][n - i - 1]);
    }
    printf("\n");
}
void vyhledejCislo(int n, int pole[n][n], int cislo)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pole[i][j] == cislo)
            {
                printf("Cislo %i nalezeno v souradnicich [%i][%i]\n", cislo, i, j);
                return;
            }
        }
    }
    printf("Cislo %i nebylo nalezeno\n", cislo);
}
void vypisPole(int n, int pole[n][n])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%2i ", pole[i][j]);
        }
        printf("\n");
    }
}





typedef struct Ssouradnice
{
    int radek;
    int sloupec;
} souradnice;

int cisloNaSouradnicich(int n, int pole[n][n], souradnice kde)
{
    if (kde.radek < 0 || kde.radek >= n || kde.sloupec < 0 || kde.sloupec >= n)
    {
        return -1;
    }
    return pole[kde.radek][kde.sloupec];
}
souradnice souradniceCisla(int n, int pole[n][n], int cislo)
{
    souradnice kde;
    kde.radek = -1;
    kde.sloupec = -1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pole[i][j] == cislo)
            {
                kde.radek = i;
                kde.sloupec = j;
                return kde;
            }
        }
    }
    return kde;
}
int main()
{
    int arr[5][5] = {};
    printf("Prazdne pole:\n");
    vypisPole(5, arr);
    naplnPole(5, arr);
    printf("Naplnene pole:\n");
    vypisPole(5, arr);
    printf("Hlavni diagonala:\n");
    vypisHlavniDiagonalu(5, arr);
    printf("Vedlejsi diagonala:\n");
    vypisVedlejsiDiagonalu(5, arr);
    vyhledejCislo(5, arr, 14);
    vyhledejCislo(5, arr, 30);

    printf("\nTest souradnic a cisla:\n\n");

    int cislo;
    souradnice kde;
    kde.radek = 3;
    kde.sloupec = 2;
    cislo = cisloNaSouradnicich(5, arr, kde);
    printf("Na souradnicich [%i][%i] je cislo %i\n", kde.radek, kde.sloupec, cislo);
    kde.radek = 0;
    kde.sloupec = 5;
    cislo = cisloNaSouradnicich(5, arr, kde);
    printf("Na souradnicich [%i][%i] je cislo %i\n", kde.radek, kde.sloupec, cislo);
    cislo = 14;
    kde = souradniceCisla(5, arr, cislo);
    printf("Cislo %i je na souradnicich [%i][%i]\n", cislo, kde.radek, kde.sloupec);
    cislo = 30;
    kde = souradniceCisla(5, arr, cislo);
    printf("Cislo %i je na souradnicich [%i][%i]\n", cislo, kde.radek, kde.sloupec);
    return 0;
}