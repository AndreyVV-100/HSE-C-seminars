// RUN-1: clang -Wall -Wextra 02-return-local.c -o rl2 && ./rl2
// RUN-2: gcc -Wall -Wextra 02-return-local.c -o rl2g && ./rl2g                        // segfault, exit 139
// RUN-3: clang -Wall -Wextra -O2 02-return-local.c -o rl2o2 && ./rl2o2               // a garbage number
// RUN-4: clang -Wall -Wextra -fsanitize=address 02-return-local.c -o rl2asan && ./rl2asan  // stack-use-after-return
// The lifetime of an automatic object ends at the closing brace of its block.
// A pointer to it stops pointing at a live object: reading through it is UB.

#include <stdio.h>
#include <stdlib.h>

int *answer(void) {
  int x = 42;
  return &x;         // x is destroyed here; both compilers warn about this exact line
}

int value(void) { return 42; }   // returning a value is always safe

int *kept(void) {
  static int s = 42;   // static storage duration: the object lives until the program ends
  return &s;
}

int *heap(int v) {
  int *p = malloc(sizeof *p);    // dynamic storage: lives until free
  if (p)
    *p = v;
  return p;
}

int main(void) {
  int *p = answer();
  printf("*p = %d   // UB: the object is dead; -O0 gives 42, -O2 gives garbage, gcc crashes\n", *p);
  printf("value() = %d\n", value());    // 42
  printf("*kept() = %d\n", *kept());    // 42
  int *h = heap(42);
  printf("*h = %d\n", h ? *h : -1);     // 42
  free(h);
  return 0;
}
