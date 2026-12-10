// RUN-1: clang -Wall -Wextra 01-bytes.c -o b1 && ./b1
// A C string is bytes in a char array, ended by the first '\0'.
// sizeof counts the whole array, strlen counts bytes before the first '\0'.

#include <stdio.h>
#include <string.h>

int main(void) {
  char word[8] = "cat";
  for (int i = 0; i < 8; i++)
    printf("%4d", word[i]);            //  99  97 116   0   0   0   0   0
  puts("");
  printf("sizeof word = %zu, strlen(word) = %zu, strlen(word + 1) = %zu\n",
         sizeof word, strlen(word), strlen(word + 1));   // 8 3 2

  char *p = word;
  printf("sizeof p = %zu   // pointer to char: not the array size\n", sizeof p);

  word[1] = '\0';                      // cut the string after the first byte
  puts(word);                          // c
  puts(word + 2);                      // t: the array now holds two strings
  return 0;
}
