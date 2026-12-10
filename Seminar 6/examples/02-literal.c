// RUN-1: clang -Wall -Wextra 02-literal.c -o b2 && ./b2
// RUN-2: clang -Wall -Wextra -DLITERAL_WRITE 02-literal.c -o b2w && ./b2w   // segfault
// char s[] = "cat" copies the bytes into the array: it can be changed.
// const char *p = "cat" points at the literal in constant memory: changing it is UB.

#include <stdio.h>
#include <string.h>

int main(void) {
  char s[] = "cat";                    // own copy of the characters
  const char *p = "cat";               // pointer to the literal

  s[0] = 'b';                          // allowed: s is our own array
  puts(s);                             // bat
  puts(p);                             // cat

  char same[] = "cat";
  printf("strcmp(same, p) = %d   // 0: same content\n", strcmp(same, p));
  printf("sizeof \"cat\" = %zu   // the literal has its own '\\0'\n", sizeof "cat");

#ifdef LITERAL_WRITE
  char *w = "cat";                     // in C a literal assigns to char *, but writing is UB
  w[0] = 'B';                          // UB: writing into the literal
  puts(w);                             // here this ends with a segfault
#endif
  return 0;
}
