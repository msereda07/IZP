//== knihovny ==
#include <stdio.h>
#include <math.h>


//== nove datove typy == 
typedef struct Sbod             //definujeme strukturu jmenem "Sbod"
{                               //se dvema polozkami
    float x;                    //polozka typu "float" jmenem "x"
    float y;                    //polozka typu "float" jmenem "y"
} bod;                          //deklarujeme jeji datovy typ "bod"

//== deklarace funkci == 
float vzdalenost(bod A, bod B);
float prumernaVzdalenost(int delka, bod pole[]);
void stredMnoziny(int delka, bod pole[], bod* S);
bod* nejblizsiBod(int delka, bod pole[], bod S);

//== definice funkci == 
float vzdalenost(bod A, bod B)  //definice funkce "vzdalenost"
{
    float dx = A.x - B.x;       //pocitame rozdil na ose X
    float dy = A.y - B.y;       //pocitame rozdil na ose Y
    return sqrt(dx*dx + dy*dy); //pocitame Pythagorovu vetu
}

float prumernaVzdalenost(int delka, bod pole[])
{
    float soucet = 0.0;
    for (int i = 0; i < delka; i++) {
        for (int j = i + 1; j < delka; j++) {
            soucet += vzdalenost(pole[i], pole[j]);
        }
    }
    return soucet / (delka * (delka - 1) / 2);
}

void stredMnoziny(int delka, bod pole[], bod* S) //definice
{
    float soucetX = 0.0;
    float soucetY = 0.0;
    for (int i = 0; i < delka; i++) {
        soucetX += pole[i].x;
        soucetY += pole[i].y;
    }
    S->x = soucetX / delka;
    S->y = soucetY / delka;
}

bod* nejblizsiBod(int delka, bod pole[], bod S) //definice
{
    bod* N = &pole[0];
    float minVzdalenost = vzdalenost(S, pole[0]);
    for (int i = 1; i < delka; i++) {
        if (vzdalenost(S, pole[i])<minVzdalenost) {
            minVzdalenost = vzdalenost(S, pole[i]);
            N = &pole[i];
        }
    }
    return N;
}


int main()                                                        //zacatek programu
{
    
    bod M[4]; //pole ctyr bodu "M" (mnozina)
    for (int i = 0; i < 4; i++) //pro vsechny prvky pole
        scanf("%f %f", &M[i].x, &M[i].y); //nacitame souradnice bodu

    float d = prumernaVzdalenost(4, M); //pocitame vzdalenost
    printf("Prumerna vzdalenost je %f\n", d);

    bod S; //bod "S" (stred)
    stredMnoziny(4, M, &S); //pocitame souradnice stredu
    printf("souradnice stredu (%.2f, %.2f)\n", S.x, S.y);

    bod* N = nejblizsiBod(4, M, S); //zjistujeme neblizsi bod
    printf("Nejblizsi prvek je (%.2f, %.2f)\n", N->x, N->y);

    return 0; //konec programu

    /*--- testovani funkci ---
    bod M1[4] = {{0.0, 0.0}, {1.0, 1.0}, {2.0, 2.0}, {2.0, 0.0}}; //prvni mnozina
    bod M2[4] = {{0.0, 0.0}, {1.0, 3.0}, {3.0, 2.0}, {3.0, 0.0}}; //druha mnozina
    float d;                                                      //prumerna vzdalensot
    bod S;                                                        //stred mnoziny
    bod* N;                                                       //ukazatel na nejblizsi bod

    printf("Prvni mnozina:\n");
    d = prumernaVzdalenost(4, M1);                                //pocitame prumernou vzdalenost
    printf("Prumerna vzdalenost je %f\n", d);                     //vypis
    stredMnoziny(4, M1, &S);                                      //pocitame souradnice stredu
    printf("Souradnice stredu  (%.2f, %.2f)\n", S.x, S.y);        //vypis
    N = nejblizsiBod(4, M1, S);                                   //zjistujeme neblizsi bod
    printf("Nejblizsi prvek je (%.2f, %.2f)\n", N->x, N->y);      //vypis

    printf("Druha mnozina:\n");
    d = prumernaVzdalenost(4, M2);                                //pocitame prumernou vzdalenost
    printf("Prumerna vzdalenost je %f\n", d);                     //vypis
    stredMnoziny(4, M2, &S);                                      //pocitame souradnice stredu
    printf("Souradnice stredu  (%.2f, %.2f)\n", S.x, S.y);        //vypis
    N = nejblizsiBod(4, M2, S);                                   //zjistujeme neblizsi bod
    printf("Nejblizsi prvek je (%.2f, %.2f)\n", N->x, N->y);      //vypis

    return 0;                                                     //konec programu
    */
}