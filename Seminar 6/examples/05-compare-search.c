// RUN-1: clang -Wall -Wextra 05-compare-search.c -o b5 && ./b5
// == compares addresses, strcmp compares contents byte by byte.
// strchr finds the first occurrence of a character, strstr finds a substring;
// when there is no match both return NULL.

#include <stdio.h>
#include <string.h>

int main(void) {
  char a[] = "cat";
  char b[] = "cat";
  printf("%d %d\n", &a[0] == &b[0], strcmp(a, b) == 0);   // 0 1: addresses differ, contents match
  printf("strcmp(\"a\", \"ab\") < 0: %d\n", strcmp("a", "ab") < 0);   // 1: the shorter prefix comes first

  char entry[] = "name=Ada";
  char *eq = strchr(entry, '=');
  if (eq != NULL)
    puts(eq + 1);                      // Ada: everything after the first '='
  printf("strchr(\"name\", '=') is NULL: %d\n", strchr("name", '=') == NULL);   // 1

  const char *text = "name=Ada Lovelace";
  const char *match = strstr(text, "Ada");
  if (match != NULL)
    puts(match);                       // Ada Lovelace: from the match to '\0'
  return 0;
}
