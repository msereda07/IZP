#include <stdio.h>
int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; i++) // cyklus pres vsechny argumenty programu
    {
        FILE *f = fopen(argv[i], "r"); // otevreni souboru
        if (f != NULL) // pokud se otevreni podarilo
        {
            int delka = 1;  // pocitadlo znaku
            char x;         // znak kam budeme nacitat
            while((x = fgetc(f)) != EOF) // cyklus cteni celeho sobuboru
            {
                delka++; // inkrementace pocitadla znaku
            }
            fclose(f);
            printf("Soubor %s obsahuje %i znaku\n", argv[i], delka);
        }
        else // jinak (pokud otevreni selhalo)
        {
            fprintf(stderr, "Soubor %s se nepodarilo otevrit\n", argv[i]);
        }
    }
    return 0;
}