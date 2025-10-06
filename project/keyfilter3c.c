#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 100

char Capitalize(char c)
{
    if (c >= 'a' && c <= 'z')
    {
        return c - 32;
    }
    return c;
}

void add_match_char(char *Matches, char c)
{
    bool isInMatches = false;
    c = Capitalize(c);
    for (size_t i = 0; i < strlen(Matches); i++)
    { // check if already in Matches
        if (Matches[i] == c)
        {
            isInMatches = true;
            break;
        }
    }
    if (!isInMatches)
        Matches[strlen(Matches)] = c;
}

int main(int argc, char *argv[])
{
    char buffer[BUFFER_SIZE];
    char Matches[BUFFER_SIZE] = "";
    bool found = false;
    bool newWord = true;
    char firstMatch[BUFFER_SIZE];
    bool singleMatch = true;

    while (scanf("%100[^\n]\n", buffer) == 1)
    {
        if (argc == 1)
        {
            for (size_t i = 0; i < strlen(buffer); i++)
            {
                if (newWord)
                {
                    newWord = false;
                    add_match_char(Matches, buffer[i]);
                }
                else if (buffer[i] == 92 && buffer[i + 1] == 'n')
                {
                    i++;
                    newWord = true;
                }
                else if (buffer[i] == EOF)
                {
                    break;
                }
            }
        }
        else if (argc == 2)
        {
            for (size_t i = 0; i < strlen(buffer); i++)
            {
                if (newWord)
                {
                    bool matchFound = true;
                    for (size_t j = 0; j < strlen(argv[1]); j++)
                    {
                        if (Capitalize(buffer[i + j]) != Capitalize(argv[1][j]))
                        {
                            matchFound = false;
                            break;
                        }
                    }
                    if (matchFound && buffer[i + strlen(argv[1])] == 92 && buffer[i + strlen(argv[1]) + 1] == 'n')
                    {
                        found = true;
                    }
                    else if (matchFound)
                    {

                        if (singleMatch)
                        {
                            for (size_t j = 0; j < strlen(argv[1]); j++)
                                firstMatch[j] = Capitalize(argv[1][j]); // copy beggining from argument
                            for (size_t j = 0; buffer[i + j + strlen(argv[1])] != 92 && buffer[i + j + strlen(argv[1]) + 1] != 'n'; j++)
                                firstMatch[strlen(argv[1]) + j] = Capitalize(buffer[i + strlen(argv[1]) + j]); // copy rest from Match(copy until \n)

                            singleMatch = false;
                        }
                        add_match_char(Matches, buffer[i + strlen(argv[1])]);
                    }
                    newWord = false;
                }
                else if (buffer[i] == 92 && buffer[i + 1] == 'n')
                {
                    i++;
                    newWord = true;
                }
                else if (buffer[i] == EOF)
                {
                    break;
                }
            }
        }

        if (found)
        {
            for (size_t i = 0; i < strlen(argv[1]); i++)
                argv[1][i] = Capitalize(argv[1][i]); // capitalize argument
            fprintf(stdout, "Found: %s%cn", argv[1], 92);
        }
        if (strlen(Matches) > 0)
        {
            if (strlen(Matches) == 1 && !found)
            {
                fprintf(stdout, "Found: %s%cn", firstMatch, 92);
            }
            else
            {
                for (size_t i = 0; i < strlen(Matches); i++)
                { // simple selection sort.
                    for (size_t j = 0; j < strlen(Matches); j++)
                    {
                        if (Matches[i] < Matches[j])
                        {
                            char tmp = Matches[i];
                            Matches[i] = Matches[j];
                            Matches[j] = tmp;
                        }
                    }
                }
                fprintf(stdout, "Enable: %s%cn", Matches, 92);
            }
        }
        else if (!found)
        {
            fprintf(stdout, "Not found%cn", 92);
        }
    }
}
