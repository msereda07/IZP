#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define WORD_SIZE 100
#define MATCHES_SIZE 50

void sortArr(char *arr)
{ // simple bubble sort
    for (size_t i = 0; i < strlen(arr); i++)
    {
        for (size_t j = i + 1; j < strlen(arr); j++)
        {
            if (arr[i] > arr[j])
            {
                char tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

void addMatchChar(char *matches, char c)
{ // add to mathches if not already in(matches as pointer)
    bool isInMatches = false;
    for (size_t i = 0; i < strlen(matches); i++)
    { // check if already in matches
        if (matches[i] == toupper(c))
        {
            isInMatches = true;
            break;
        }
    }
    if (!isInMatches) // add to matches if not already in
        matches[strlen(matches)] = toupper(c);
}

int main(int argc, char *argv[])
{

    size_t i = 0; // index for letter in word
    char c;       // current char

    char word[WORD_SIZE] = {0};       // current word
    char firstMatch[WORD_SIZE] = {0}; // full/partial match
    char matches[MATCHES_SIZE] = {0}; // possible next chars

    bool matchFound = true;         // indicates if word at current index still matches key
    bool fullMatch = false;         // indicates if full match was found
    bool isPartialMatch = false;    // flag to write partial match only once
    bool singlePartialMatch = true; // indicates if only one partial match was found

    if (argc == 1)
    {
        argv[1] = "";
    }
    else if (argc == 2)
    {
        if (strlen(argv[1]) > WORD_SIZE){
            fprintf(stderr, "ERROR: Key too long\n");
            return 1;
        }
        for (size_t i = 0; i < strlen(argv[1]); i++)
            argv[1][i] = toupper(argv[1][i]);
    }
    else
    {
        fprintf(stderr, "ERROR: Wrong number of arguments\n");
        return 1;
    }

    while ((c = getchar()) != EOF)
    {                   // read char by char
        c = toupper(c); // convert to uppercase
        if (c == '\n')
        {
            if (isPartialMatch)
            {
                strcpy(firstMatch, word);
                isPartialMatch = false;
            }
            if (matchFound && strlen(word) == strlen(argv[1]))
            { // full match
                strcpy(firstMatch, word);
                fullMatch = true;
                singlePartialMatch = false;
            }
            matchFound = true; // reset variables for next word
            word[0] = '\0';
            i = 0;
            continue;
        }
        else if (i < strlen(argv[1]) && matchFound)
        { // compare with key
            if (c != argv[1][i])
                matchFound = false;
        }
        else if (i == strlen(argv[1]) && matchFound)
        { // if key matched, add next char to matches and save that word
            if (singlePartialMatch)
            {
                if (strlen(firstMatch) > 0)
                { // if first match already written, then its not single
                    singlePartialMatch = false;
                }
                else
                {
                    isPartialMatch = true; // saving word to firstMatch(saves only first match)
                }
            }
            addMatchChar(matches, c); // add char to matches
        }

        word[i] = c; // writing current char to word and increasing counter
        i++;
        word[i] = '\0';
    }

    if (fullMatch) // first check for full match
    {
        fprintf(stdout, "Found: %s\n", firstMatch);
    }
    if (strlen(matches) > 0) // then check for partial matches
    {
        if (singlePartialMatch)
        {
            fprintf(stdout, "Found: %s\n", firstMatch);
        }
        else
        {
            sortArr(matches);
            fprintf(stdout, "Enable: %s\n", matches);
        }
    }
    else if (!fullMatch) // if no matches found
    {
        fprintf(stdout, "Not found\n");
    }
}