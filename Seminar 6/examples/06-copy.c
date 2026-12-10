// RUN-1: clang -Wall -Wextra 06-copy.c -o b6 && ./b6
// strcpy copies the string with '\0', strcat appends after the existing '\0'.
// The destination must fit strlen(dst) + strlen(src) + 1 bytes.
// Bounded variants: you pass the capacity yourself and finish the string.

#include <stdio.h>
#include <string.h>

int main(void) {
  char path[6];
  strcpy(path, "cat");                 // copies 4 bytes: 'c', 'a', 't', '\0'
  strcat(path, ".c");                  // appends after the existing '\0'
  puts(path);                          // cat.c: 3 + 2 + 1 = 6 bytes, fits exactly

  char dst[6];
  strncpy(dst, "cat.c is long", sizeof dst - 1);   // at most 5 bytes copied
  dst[sizeof dst - 1] = '\0';                      // strncpy may leave no '\0'
  printf("[%s]\n", dst);                           // [cat.c]

  char tag[4] = "a";
  strncat(tag, "bcdef", sizeof tag - strlen(tag) - 1);   // only what fits: "bc"
  printf("[%s]\n", tag);                           // [abc]

  char full[5] = {'a', 'b', 'c', 'd', 'e'};        // no '\0' inside
  printf("strnlen(full, 3) = %zu\n", strnlen(full, 3));   // 3: stopped at the limit (POSIX)
  return 0;
}
