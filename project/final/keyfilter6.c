#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Helpers

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

typedef const char *String; // alias for string

// Convert to upper case
void ptr_to_upper(char *ptr, size_t length)
{
    for (size_t i = 0; i < length; i++)
    {
        ptr[i] = toupper(ptr[i]);
    }
}

// Char_Table

#define CHAR_TABLE_SIZE 256 // Fixed size table for ASCII chars

// Char_Table structure
typedef struct
{
    bool table[CHAR_TABLE_SIZE];
} Char_Table;

// Inserts char into the table
void char_table_insert(Char_Table *self, int c) { self->table[c] = true; }
// Checks if char is in the table
bool char_table_has(Char_Table *self, int c) { return self->table[c]; }

// Buffer

#define BUFFER_SIZE 256 // Fixed size buffer

// Buffer structure
typedef struct
{
    char ptr[BUFFER_SIZE];
    int length;
} Buffer;

// Appends char to the buffer if there is space
void buffer_append(Buffer *self, char c)
{
    if (self->length < BUFFER_SIZE)
    {
        self->ptr[self->length++] = c;
    }
}

// Appends string to the buffer char by char
void buffer_append_string(Buffer *self, String str)
{
    for (char *ptr = (char *)str; *ptr; ptr++)
    {
        buffer_append(self, *ptr);
    }
}

// Clears the buffer
void buffer_clear(Buffer *self) { self->length = 0; }

// Copies content from one buffer to another
void buffer_copy(Buffer *to, Buffer *from)
{
    size_t len = from->length < BUFFER_SIZE ? from->length : BUFFER_SIZE;
    memcpy(to->ptr, from->ptr, len);
    to->length = len;
}

// Converts buffer content to upper case
void buffer_to_upper(Buffer *self) { ptr_to_upper(self->ptr, self->length); }

// Creates a buffer from a string
Buffer buffer_from_string(String str)
{
    Buffer self = {0};
    buffer_append_string(&self, str);
    return self;
}

// Checks if buffer starts with the given prefix
bool buffer_starts_with(Buffer *self, Buffer *prefix)
{
    if (self->length < prefix->length)
        return false;
    return memcmp(self->ptr, prefix->ptr, prefix->length) == 0;
}

// Sorts the buffer content in ascending order using bubble sort
void buffer_sort(Buffer *self)
{
    if (self->length < 2)
        return;
    for (size_t i = 0; i < self->length - 1; i++)
    {
        for (size_t j = i + 1; j < self->length; j++)
        {
            if (self->ptr[i] > self->ptr[j])
            {
                char t = self->ptr[i];
                self->ptr[i] = self->ptr[j];
                self->ptr[j] = t;
            }
        }
    }
}

// Cursor

// Simple cursor for reading input char by char
typedef struct
{
    char it;
} Cursor;

// Gets current char without consuming it
char cursor_it(Cursor *self) { return self->it; }

// Consumes current char and reads the next one
char cursor_eat(Cursor *self)
{
    char it = cursor_it(self);
    self->it = getchar();
    return it;
}

// Parser

// Main parser structure
typedef struct
{
    Cursor cursor;
    Char_Table chars;
    Buffer key, address, candidate, answer;
    bool strict_found;
    size_t matches;
} Parser;

// Creates a parser with the given key
Parser create_parser(String key)
{
    Parser self = {0};
    cursor_eat(&self.cursor);
    buffer_append_string(&self.key, key);
    buffer_to_upper(&self.key);
    return self;
}

// Gets current char without consuming it
char parser_it(Parser *self) { return cursor_it(&self->cursor); }

// Consumes current char and reads the next one
char parser_eat(Parser *self) { return cursor_eat(&self->cursor); }

// Parses an address line until newline or EOF
void parser_parse_address(Parser *self)
{
    while (parser_it(self) != '\n' && parser_it(self) != EOF)
    {
        buffer_append(&self->address, parser_eat(self));
    }
    // Consume newline if present
    if (parser_it(self) == '\n')
        parser_eat(self);
}

void parser_parse_all(Parser *self)
{
    while (parser_it(self) != EOF)
    {                                    // main loop
        parser_parse_address(self);      // read address
        buffer_to_upper(&self->address); // to upper

        if (buffer_starts_with(&self->address, &self->key))
        {
            char next = self->address.ptr[self->key.length]; // next char

            if (!self->strict_found)
            { // first candidate
                buffer_copy(&self->candidate, &self->address);
            }

            if (self->key.length == self->address.length)
            {                              // strict match
                self->strict_found = true; // mark strict found
            }
            else if (!char_table_has(&self->chars, next))
            {                                          // new char
                char_table_insert(&self->chars, next); // insert to table
                buffer_append(&self->answer, next);    // add to answer
            }

            self->matches++; // increment matches
        }

        buffer_clear(&self->address); // clear address for next line
    }
}

void parser_print_results(Parser *self)
{
    // First case - strict match or single candidate
    if (self->strict_found || self->matches == 1)
    {
        printf("Found: %.*s\n", self->candidate.length, self->candidate.ptr);
    }

    // Second case - multiple candidates
    if (self->matches != 1 && self->answer.length > 0)
    {
        buffer_sort(&self->answer);
        printf("Enable: %.*s\n", self->answer.length, self->answer.ptr);
    }

    // Third case - no matches
    if (self->matches == 0)
    {
        printf("Not found\n");
    }
}

int main(int argc, String argv[])
{
    // Check arguments
    if (argc > 2)
    {
        eprintf("Usage: %s [key]\n", argv[0]);
        return 1;
    }

    // Get key from arguments or use empty string
    String key = argc > 1 ? argv[1] : "";

    // Create and run parser
    Parser parser = create_parser(key);
    parser_parse_all(&parser);
    parser_print_results(&parser);

    return 0;
}
