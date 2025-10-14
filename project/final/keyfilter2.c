#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

void addChar(char *lett, char c)
{
    int l = strlen(lett);
    if (l < 100)
    {
        lett[l] = toupper(c);
    }
    lett[l + 1] = '\0';
}

int checkIn(char *lett, char c)
{
    if (lett == NULL || lett[0] == '\0')
        return 0;
    for (int i = 0; lett[i]; i++)
    {
        if (lett[i] == toupper(c))
        {
            return 1;
        }
    }
    return 0;
}

void sortArr(char *arr){  //simple-dimple bubble sort
    for(size_t i=0;i<strlen(arr);i++){
        for(size_t j=i+1;j<strlen(arr);j++){
            if(arr[i]>arr[j]){
                char tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

int matchAt(char *adresy, char *after_letters, int i)
{
    int len = strlen(after_letters);
    for (int j = 0; j < len; j++)
    {
        if (tolower(adresy[i + j]) != tolower(after_letters[j]))
        {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[])
{
    char adresy[1001] = "";
    char lett[101] = "";
    char found_city[101] = "";
    
    char city[101] = "";

    int c;
    int idx = 0;
    while ((c = getchar()) != EOF && idx < 1000)
    {
        adresy[idx++] = (char)c;
    }
    adresy[idx] = '\0';

    if (argc == 1)
    {
        argv[1] = "";
        // for (int i = 0; adresy[i]; i++)
        // {
        //     if (i == 0)
        //     {
        //         addChar(lett, adresy[i]);
        //     }
        //     else if (adresy[i - 1] == '\n' && !checkIn(lett, adresy[i]))
        //     {
        //         addChar(lett, adresy[i]);
        //     }
        // }
        // printf("%s", lett);
        // return 0;
    }

    int input_len = strlen(argv[1]);
    int count_matches = 0;
    bool exact_match = false;

    for (int i = 0; adresy[i]; i++)
    {
        // Перевіряємо, чи це початок рядка
        if (i == 0 || adresy[i - 1] == '\n')
        {
            if (matchAt(adresy, argv[1], i))
            {
                count_matches++;

                // Перевіряємо, чи це точний збіг (після префікса йде \n або \0)
                if (adresy[i + input_len] == '\n' || adresy[i + input_len] == '\0')
                {
                    exact_match = true;
                    // Зберігаємо знайдене місто
                    int j = 0;
                    int start = i;
                    while (adresy[start] != '\n' && adresy[start] != '\0')
                    {
                        found_city[j++] = toupper(adresy[start++]);
                    }
                    found_city[j] = '\0';
                }
                else
                {
                    int j = 0;
                    int start = i;
                    while (adresy[start] != '\n' && adresy[start] != '\0')
                    {
                        city[j++] = toupper(adresy[start++]);
                    }
                    city[j] = '\0';
                    // Це частковий збіг - додаємо наступну літеру
                    char next_char = adresy[i + input_len];
                    if (next_char != '\0' && next_char != '\n' && !checkIn(lett, next_char))
                    {
                        addChar(lett, next_char);
                    }
                }
            }
        }
    }

    // Виводимо результат
    // НОВЫЙ, ПРАВИЛЬНЫЙ БЛОК ВЫВОДА
    if (exact_match)
    {
        // 1. Приоритет - точное совпадение
        printf("Found: %s\n", found_city);
    }
    if (count_matches > 0)
    {
        if(count_matches==1){
            printf("Found: %s\n", city);
        }else{        
            // 2. Если точного совпадения нет, выводим доступные буквы
            sortArr(lett);
            printf("Enable: %s\n", lett);
        }
    }
    else
    {
        // 3. Иначе - ничего не найдено
        printf("Not found\n");
    }

    return 0;
}