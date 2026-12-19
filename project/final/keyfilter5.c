#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define WORD_SIZE 101   // max size of each word
#define MATCHES_SIZE 50 // max number of individual matches

#define eprintf(...) fprintf(stderr, __VA_ARGS__) // macro for error printing

// struct to hold needed state variables
typedef struct SKeyFilterState 
{
    char firstMatch[WORD_SIZE];
    char matches[MATCHES_SIZE];
    bool fullMatch;
    bool singlePartialMatch;
} KeyFilterState;


// struct to hold state of current word
typedef struct SWordState 
{ 
    char word[WORD_SIZE];
    size_t index;
    bool matchFound;
    bool isPartialMatch;
} WordState;

 // simple bubble sort
void sort_array(char *arr)
{ 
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


// add to matches if not already in(matches as pointer)
void add_match_char(char *matches, char c)
{ 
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

// key as pointer to pointer to argv[1]
bool handle_args(int argc, char *argv[], char **key) 
{
    if (argc > 2) // error if more than one argument
    {
        eprintf("ERROR: Wrong number of arguments\n");
        return false;
    }
    else if (argc == 2)
    {
        if (strlen(argv[1]) > WORD_SIZE) // error if key is too long
        {
            eprintf("ERROR: Key too long\n");
            return false;
        }
        *key = argv[1];
        for (size_t i = 0; i < strlen(*key); i++)
        { // write key to uppercase char by char
            (*key)[i] = toupper((*key)[i]);
        }
    } // if argc == 1, key has default value ""
    return true;
}

// process word at newline
void handle_newline(const char *key, KeyFilterState *state, WordState *wordState)
{ 
    if (wordState->isPartialMatch)
    { // if word is longer than key and has key in it, save it to firstMatch
        strcpy(state->firstMatch, wordState->word);
    }
    if (wordState->matchFound && strlen(wordState->word) == strlen(key))
    { // if key fully matches word, save it to firstMatch
        strcpy(state->firstMatch, wordState->word);
        state->fullMatch = true;
        state->singlePartialMatch = false;
    }
    // reset word state for next word
    wordState->isPartialMatch = false;
    wordState->matchFound = true;
    wordState->word[0] = '\0';
    wordState->index = 0;
}

// process single char of word and write it to word
void handle_char(char c, const char *key, KeyFilterState *state, WordState *wordState)
{ 
    if (wordState->index < strlen(key) && wordState->matchFound)
    { // comparing char with key if still matching
        if (c != key[wordState->index])
            wordState->matchFound = false;
    }
    else if (wordState->index == strlen(key) && wordState->matchFound)
    { // if key matched, add next char to matches and save that word
        if (state->singlePartialMatch)
        {
            if (strlen(state->firstMatch) > 0)
            { // if first match already written, then its not single
                state->singlePartialMatch = false;
            }
            else
            { // save first partial match on next newline
                wordState->isPartialMatch = true;
            }
        }
        add_match_char(state->matches, c); // add char to matches
    }
    // write char to word and increment index
    wordState->word[wordState->index] = c;
    wordState->index++;
    wordState->word[wordState->index] = '\0';
}
// logic for processing input and filling state
void process_input(const char *key, KeyFilterState *state)
{                                                
    WordState wordState = {{0}, 0, true, false}; // initializing word state

    char c; // current character

    while ((c = getchar()) != EOF)
    { // read char by char
        c = toupper(c);
        if (c == '\n')
        { // if newline, process current word
            handle_newline(key, state, &wordState);
        }
        else
        { // else process char of current word
            handle_char(c, key, state, &wordState);
        }
    }
}

// logic for printing results
void print_results(const KeyFilterState *state) 
{
    // print first match if full match found
    if (state->fullMatch)
    {
        fprintf(stdout, "Found: %s\n", state->firstMatch);
    }
    if (strlen(state->matches) > 0)
    {
        if (state->singlePartialMatch) // print first partial match if no other matches found
        {
            fprintf(stdout, "Found: %s\n", state->firstMatch);
        }
        else
        {
            char sorted_matches[MATCHES_SIZE]; // creating new array for sorting bcs state is const
            strcpy(sorted_matches, state->matches);
            sort_array(sorted_matches);
            fprintf(stdout, "Enable: %s\n", sorted_matches); // print sorted array
        }
    }
    else if (!state->fullMatch)
    {
        fprintf(stdout, "Not found\n");
    }
}

int main(int argc, char *argv[])
{
    char *key = ""; // default value for argc == 1
    if (!handle_args(argc, argv, &key))
    {
        return 1;
    }

    KeyFilterState State = {// creating variable containing all results
                            .firstMatch = {0},
                            .matches = {0},
                            .fullMatch = false,
                            .singlePartialMatch = true};

    process_input(key, &State);
    print_results(&State);

    return 0;
}