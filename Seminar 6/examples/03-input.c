// RUN-1: clang -Wall -Wextra 03-input.c -o b3 && printf 'hello world\n42' | ./b3
// fgets reads a whole line and keeps '\n'; scanf("%127s") reads one word
// and leaves room for '\0' in char[128]. At the end of input fgets returns NULL.

#include <stdio.h>
#include <string.h>

int main(void) {
  char line[128];
  if (fgets(line, sizeof line, stdin)) {
    char *nl = strchr(line, '\n');
    if (nl != NULL)
      *nl = '\0';                      // cut the newline fgets kept
    printf("fgets: [%s]\n", line);     // [hello world]
  }

  if (scanf("%127s", line) == 1)
    printf("scanf: [%s]\n", line);     // [42]: one word

  if (fgets(line, sizeof line, stdin) == NULL)
    puts("fgets: NULL, end of input");
  return 0;
}
