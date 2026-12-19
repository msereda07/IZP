/**
 * Zkouska 2025/26
 * 1. termin 2026-01-15
 * skupina A
 *
 * Zadani je v komentari, jedno z moznych reseni mimo komentar.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/** Task 1
 * Hodnota dnu pondeli = 1 az nedele = 7.
 * Implementujte funkci, ktera vypocte hodnotu vcerejska a zitrka (doplnte za '...').

int getTomorrow(int today)
{
    return ...;
}

int getYesterday(int today)
{
    return ...;
}
*/

int getTomorrow(int today)
{
    return today % 7 + 1;
}

int getYesterday(int today)
{
    return (today + 5) % 7 + 1;
    // nebo s vyuzitim ternalniho operatoru:
    return today == 1 ? 7 : (today + 6) % 7;

}

/** Task 2
 * Implementujte funkci swap_arrays, ktera vymeni cast pole arr1[] od indexu idx1 o delce len s casti pole arr2[] od indexu idx[2] se stejnou delku len.
 * Prepokladame, ze arr1[] ma delku alespon idx1 + len, arr2[] alespon idx2 + len
 * Vyuzijte pomocnou funkci void swap().

void swap(int *first, int *second)
{
    ...
}

@param arr1 prvni pole
@param idx1 index prvniho pole, od ktereho vkladat druhe pole
@param arr2 druhe pole
@param idx2 index druheho pole, od ktereho vkladat prvniho pole
@param len delka vymenene casti

void swap_arrays(int arr1[], int idx1, int arr2[], int idx2, int len)
{
    for (int i = ...)
    {
        swap(...);
    }
}
*/

void swap(int *first, int *second)
{
    int tmp = *first;
    *first = *second;
    *second = tmp;
}

void swap_arrays(int arr1[], int idx1, int arr2[], int idx2, int len)
{
    for (int i = 0; i < len; i++)
    {
        swap(&arr1[idx1 + i], &arr2[idx2 + i]);
    }
}

/** Task 3
 * Implementujte funkci, ktera vypise posloupnost celych cisel od 0 do n.
 * Funkci implementujte pomoci rekurze.

 * Priklad pouziti:
 * pro 3 vypise funkce '0 1 2 3'
 * pro 1 vypise funkce '0 1'
 * pro 0 vypise funkce '0'

void posloupnost(unsigned n)
{
    ...
}
*/

void posloupnost(unsigned n)
{
    if (n > 0)
        posloupnost(n - 1);
    printf("%d ", n);
}

/** Task 4
 * Funkce binary_search, opravit chybu v kodu
 */

/** Task 5
 * Overte, zda je jednosmerny seznam serazeny podle abecedy.
 * Vyuzijte k tomu knihovni fuknci strcmp(char *s1, char *s2), ktera vraci 0, kdyz je s1 stejne jako s2,
 * zapornou hodnotu, kdyz je s1 pred s2 a kladnou hodnotu, kdyz je s1 za s2.
 *
 * Byly zadane struktury a funkce parametr funkce
int isSortedByName(tlist *head)
{
    ...
}
 * Napiste funkci isSortedByName.
*/

typedef struct data
{
    char name[52];
    int year;
} tdata;

typedef struct item titem;
struct item
{
    tdata data;
    titem *next;
};

typedef struct list
{
    // something *head;
    titem *next;
} tlist;

// Reseni:

int isSortedByName(tlist *head)
{
    if (head == NULL || head->next == NULL) {
        fprintf(stderr, "Given list is empty.\n");
        return EXIT_FAILURE;
    }

    titem *current = head->next;

    while (current->next != NULL)
    {
        if (strcmp(current->data.name, current->next->data.name) > 0)
        {
            fprintf(stderr, "Given list is not sorted by name.\n");
            return EXIT_FAILURE;
        }
        current = current->next;
    }
    return EXIT_SUCCESS;
}

/** Task 6
 * Zjistite, jake hodnoty maji promenne a[0], a[1], b na danych mistech v kodu (vzdy po provedeni radku).
 * (asi to neni uplne presne, ale neco podobneho, proste ukazatele)
 */

void task6()
{
    int a[2] = {5, 0};
    float b = -1.0 / 10;
    int *c;
    float *d = &b;
    c = &a[0];

    a[1] = a[0] % 2; // a[1] = ?
    *c = b == -0.1 ? 0 : 1; // a[0] = ?
    d = 5 + d; // d = ?
    a[1] = a[1] << 3; // a[1] = ?
}

/** Task 7
 * Funkce sum_ones ma vratit pocet jednicek v poli arr. Napiste jeden jednotkovy test vyuzivajici pole data.
 * Jednotkovy test nesmi obsahovat ridici konstrukci if.
/*
 * @desc Funkce vrati pocet jednicek v poli arr
 * @param arr Ukazatel na prvni prvek v poli
 * @param n Pocet prvku v poli
 * @return Pocet jednicek v poli omezene argumentem n. Vrati zaporne cislo, pokud n <= 0

int sum_ones(int *arr, int n);

Reseni:
int data[] = { 0, 1, 2, 1 }
// zde doplnte priznaky jednotkoveho testu
*/

/** Reseni:
 * Bez pouziti ternalniho operatoru (ktery je logicky porad vetveni, stejne jako if):
 * Vyraz 'arr[i] == 1' ma hodnotu 1, pokud plati, nebo hodnotu 0, pokud neplati => muzu to vyuzit u scitani.
 */
int sum_ones(int *arr, unsigned n)
{
    if (n <= 0)
        return -1;

    unsigned num_of_ones = 0;

    for (unsigned i = 0; i < n; i++)
    {
        num_of_ones += arr[i] == 1;
    }

    return num_of_ones;
}

/** Task 8
 * Byla vypsana cast mainu, kde program pomoci funkci (jejich obsah byl neznamy) pracoval se souborem obsahujici cisla ze stdin,
 * Cisla serazoval vzestupne, vybral pouze prvocisla a odstranil duplicity.
 * Vystupem byl pocet unikatnich prvocisel.
 * Vime, ze v programu je chyba ve funkci remove_duplicates.
 *
 * Ukolem bylo vybrat nezbytne nutne minimum kroku pro odstaneni chyby.
 * Dane kroky vypadaly zhruba takto:
    * Zakomentovat radek 434 (s funkci pro nacteni souboru).
    * Zakomentovat radek 436 (s funkci pro serazeni cisel).
    * Zakomentovat radek 438 (s fuknci pro vybrani pouze prvocisel).
    * Zakomentovat radek 440 (s funkci remove_duplicates).
    * Pripravit jednoduchy soubor s prvocisly bez duplicit.
    * Pripravit jednoduchy soubor s prvocisly s duplicitami.
    * Pripravit slozity soubor obsahujici nahodna cisla.
    * Za radek 440 (za funkci remove_duplicates) pridat funkci, ktera bude tisknout pole.
    * Prelozit program s -g a spustit debugger.
    * Pridat breakpoint na 440 a krokovat (step/next).
    * Prelozit program a spustit na stdout.
 */

int main()
{
    printf(">>> Zkouska 2025/26 - 1. termin 2026-01-15 <<<\n\n");

    // Task 1
    printf("> Task 1:\n");
    int error_occurred = 0;

    for (int i = 1; i <= 7; i++)
    {
        if (getTomorrow(i) != i % 7 + 1)
        {
            fprintf(stderr, "Error occurred while counting getTomorrow(%d).\n", i);
            printf("Your result: tomorrow = %d\n", getTomorrow(i));
            printf("Correct result: tomorrow = %d\n\n", i % 7 + 1);
            error_occurred += 1;
        }

        if (getYesterday(i) != (i + 5) % 7 + 1)
        {
            fprintf(stderr, "Error occurred while counting getYesterday(%d).\n", i);
            printf("Your result: yesterday = %d\n", getYesterday(i));
            printf("Correct result: yesterday = %d\n\n", (i + 5) % 7 + 1);
            error_occurred += 1;
        }
    }

    if (error_occurred == 0)
    {
        printf("Functions getTomorrow() and getYesterday() return correct values.\n\n");
    }

#if 0
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 1, getTomorrow(1), getYesterday(1));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 2, getTomorrow(2), getYesterday(2));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 3, getTomorrow(3), getYesterday(3));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 4, getTomorrow(4), getYesterday(4));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 5, getTomorrow(5), getYesterday(5));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 6, getTomorrow(6), getYesterday(6));
    printf("today = %d, tomorrow = %d, yesterday = %d\n", 7, getTomorrow(7), getYesterday(7));
#endif

    // Task 2
    int arr1[10] = {1, 2, 3, 4, 5};
    int arr2[10] = {6, 7, 8};
    int idx1 = 3;
    int idx2 = 1;
    int len = 2;

    swap_arrays(arr1, idx1, arr2, idx2, len);

    printf("> Task 2:\n");
    printf("Arr1: ");
    for(int i = 0; i < 10; i++)
    {
        printf("%d ", arr1[i]);
    }

    printf("\nArr2: ");
    for(int i = 0; i < 10; i++)
    {
        printf("%d ", arr2[i]);
    }
    printf("\n\n");

    // Task 3
    printf("> Task 3\n");
    posloupnost(3);
    putchar('\n');
    posloupnost(1);
    putchar('\n');
    posloupnost(0);
    printf("\n\n");

    // Task 4
    printf("> Task 4 - binary search\n\n");

    // Task 5
    printf("> Task 5 - linked list\n");

    tlist *list = (tlist *)malloc(sizeof(tlist));
    titem *first = (titem *)malloc(sizeof(titem));
    titem *second = (titem *)malloc(sizeof(titem));
    titem *third = (titem *)malloc(sizeof(titem));

    list->next = first;

    strcpy(first->data.name, "Cyril");
    first->next = second;

    strcpy(second->data.name, "Tomas");
    second->next = third;

    strcpy(third->data.name, "Martin");
    third->next = NULL;

    if(isSortedByName(list) == EXIT_SUCCESS)
    {
        printf("Given list is sorted by name.\n");
    }

    if(list != NULL)
        free(list);
    if(first != NULL)
        free(first);
    if(second != NULL)
        free(second);
    if(third != NULL)
        free(third);

    putchar('\n');

    // Task 6
    printf("> Task 6 - value of a[0], a[1], b\n\n");

    // Task 7
    int data[] = { 0, 1, 2, 1 };
    unsigned size_of_data = 4;

    printf("> Task 7:\n");
    printf("num_of_ones = %d\n\n", sum_ones(data, size_of_data));

    // Task 8
    printf("> Task 8 - debugging.\n");

    return EXIT_SUCCESS;
}
