// RUN-1: clang -Wall -Wextra 06-func-pointers.c -o fp6 && ./fp6
// RUN-2: clang -Wall -Wextra -DNULL_CALL 06-func-pointers.c -o fp6n && ./fp6n   // segfault
// In an expression a function name becomes a pointer, so `= add` needs no cast.
// op(2, 3) and (*op)(2, 3) are the same call: the brackets only group the name with *.

#include <stdio.h>
#include <stdlib.h>

typedef int (*binop_t)(int, int);   // pointer to a function (int, int) -> int
typedef void (*cmd_t)(void);

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int apply(int a, int b, binop_t op) { return op(a, b); }   // op is chosen at run time: a callback

void help(void) { puts("help"); }
void load(void) { puts("load"); }
void save(void) { puts("save"); }

int cmp(const void *a, const void *b) {
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);   // x - y can overflow, this form cannot
}

int main(void) {
  binop_t op = add;
  char sign = '-';
  if (sign == '-')
    op = sub;
  printf("op(7,2) = %d, (*op)(7,2) = %d\n", op(7, 2), (*op)(7, 2));   // sign '-' -> 5 5

  printf("apply(7,2,add) = %d, apply(7,2,sub) = %d\n", apply(7, 2, add), apply(7, 2, sub));  // 9 5

  cmd_t table[] = {help, load, save};
  for (size_t i = 0; i < sizeof table / sizeof table[0]; i++)
    table[i]();

  int a[] = {3, 1, 2};
  qsort(a, 3, sizeof a[0], cmp);        // qsort takes the comparator as a function pointer
  printf("qsort: %d %d %d\n", a[0], a[1], a[2]);   // 1 2 3

#ifdef NULL_CALL
  binop_t bad = NULL;
  printf("%d\n", bad(1, 2));            // UB: the program crashes here
#endif
  return 0;
}
