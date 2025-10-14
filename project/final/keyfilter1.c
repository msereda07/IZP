#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

#define panic(fmt, ...)                                                    \
  do                                                                       \
  {                                                                        \
    eprintf("%s:%d: panic at %s: " fmt "\n", __FILE__, __LINE__, __func__, \
            __VA_ARGS__);                                                  \
    exit(1);                                                               \
  } while (0)

typedef const char *string_t;

string_t string_to_upper(string_t str)
{
  string_t s = str;
  while ((*(char *)s = toupper(*s)))
    s++;
  return str;
}

static char it = 0;

char eat() { return it = getchar(); }

#define BUFFER_SIZE 256

int main(int argc, string_t argv[])
{
  string_t key = argc > 1 ? argv[1] : "";
  size_t key_len = argc > 1 ? strlen(key) : 0;

  if (argc > 2)
  {
    eprintf("Usage: %s [KEY]\n", argv[0]);
    return 1;
  }

  if (argc > 1)
    string_to_upper(key);

  bool ch_table[256] = {0};

  char answer_buff[BUFFER_SIZE] = {0};
  size_t answer_len = 0;

  size_t matches = 0;

  bool strict_found = false;
  char candidate_buff[BUFFER_SIZE] = {0};
  size_t candidate_len = 0;

  char address_buff[BUFFER_SIZE] = {0};
  size_t address_len = 0;

  eat();

  while (it != EOF)
  {
    while (it != '\n' && it != EOF)
    {
      address_buff[address_len++] = it;
      eat();
    }
    if (it == '\n')
      eat();

    string_to_upper(address_buff);

    if (strncmp(key, address_buff, key_len) == 0)
    {
      char a = address_buff[key_len];

      if (!strict_found)
      {
        candidate_len = address_len;
        memcpy(candidate_buff, address_buff, candidate_len);
      }

      if (key_len == address_len)
      {
        strict_found = true;
      }
      else if (!ch_table[(int)a])
      {
        ch_table[(int)a] = true;
        answer_buff[answer_len++] = a;
      }

      matches++;
    }

    address_len = 0;
  }

  if (strict_found || matches == 1)
  {
    printf("Found: %.*s\n", (int)candidate_len, candidate_buff);
  }

  if (matches != 1 && answer_len > 0)
  {
    if (answer_len > 1)
    {
      for (size_t i = 0; i < answer_len - 1; i++)
      {
        for (size_t j = i + 1; j < answer_len; j++)
        {
          if (answer_buff[i] > answer_buff[j])
          {
            char t = answer_buff[i];
            answer_buff[i] = answer_buff[j];
            answer_buff[j] = t;
          }
        }
      }
    }
    printf("Enable: %.*s\n", (int)answer_len, answer_buff);
  }

  if (matches == 0)
  {
    printf("Not found\n");
  }

  return 0;
}
