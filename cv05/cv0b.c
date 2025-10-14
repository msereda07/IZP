#include <stdio.h>
#include <math.h>
// #include <stdlib.h>
typedef struct Sbod // vytvarime strukturu
{
    float x;
    float y;
} bod;

typedef struct Strojuhelnik // vytvarime strukturu
{                           //"Strojuhelnik" s polozkami
    bod A;                  // bod "A"
    bod B;                  // bod "B"
    bod C;                  // bod "C"
} trojuhelnik;              // struktura je typu "trojuhelnik"

float obvod(trojuhelnik T)
{
    float a = sqrt((T.B.x - T.A.x) * (T.B.x - T.A.x) + (T.B.y - T.A.y) * (T.B.y - T.A.y));
    float b = sqrt((T.C.x - T.B.x) * (T.C.x - T.B.x) + (T.C.y - T.B.y) * (T.C.y - T.B.y));
    float c = sqrt((T.A.x - T.C.x) * (T.A.x - T.C.x) + (T.A.y - T.C.y) * (T.A.y - T.C.y));
    return a + b + c; // suma stran
}
float obsah(trojuhelnik T)
{
    float a = sqrt((T.B.x - T.A.x) * (T.B.x - T.A.x) + (T.B.y - T.A.y) * (T.B.y - T.A.y));
    float b = sqrt((T.C.x - T.B.x) * (T.C.x - T.B.x) + (T.C.y - T.B.y) * (T.C.y - T.B.y));
    float c = sqrt((T.A.x - T.C.x) * (T.A.x - T.C.x) + (T.A.y - T.C.y) * (T.A.y - T.C.y));
    float s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c)); // obsah pres Heronuv vzorec
}

bod teziste(trojuhelnik T)
{
    bod S;                        
    S.x = (T.A.x + T.B.x + T.C.x) / 3;
    S.y = (T.A.y + T.B.y + T.C.y) / 3;
    return S;                     
}

int main() // zacatek programu
{
    trojuhelnik T;                                // vytvarime trojuhelnik jmenem "T"
    scanf("%f %f", &T.A.x, &T.A.y);               // nacitame souradnice vrcholu "A"
    scanf("%f %f", &T.B.x, &T.B.y);               // nacitame souradnice vrcholu "B"
    scanf("%f %f", &T.C.x, &T.C.y);               // nacitame souradnice vrcholu "C"
    printf("Obvod = %.3f\n", obvod(T));           // pocitame a vypisujeme obvod
    printf("Obsah = %.3f\n", obsah(T));           // pocitame a vypisujeme obsah
    bod S = teziste(T);                           // pocitame teziste
    printf("Teziste = (%.3f, %.3f)\n", S.x, S.y); // vypisujeme teziste
    return 0;                                     // konec programu
}