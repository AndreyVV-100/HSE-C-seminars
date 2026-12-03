// RUN-1: clang -Wall -Wextra 05-declarations.c -o dc5 && ./dc5
// RUN-2: clang -Wall -Wextra -DCONST_WRITE 05-declarations.c -o dc5cw   // compile error: read-only
// RUN-3: clang -Wall -Wextra -DQ_REPOINT 05-declarations.c -o dc5qr     // compile error: q is const
// Read a declaration from the name outwards: without brackets, [] binds to the name before *.
// typedef names a whole type, so int_ptr x, y makes both of them pointers.

#include <stdio.h>

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int *larger(int *p, int *q) { return *p > *q ? p : q; }   // int *f(int, int): a function returning int *

int main(void) {
  int values[4] = {1, 2, 3, 4};
  int *a[4];              // a: array of 4 pointers to int
  int (*b)[4] = &values;  // b: pointer to an array of 4 int
  int *f = larger(&values[0], &values[3]);
  printf("sizeof: f=%zu a=%zu b=%zu, (*b)[2]=%d\n", sizeof f, sizeof a, sizeof b, (*b)[2]);  // 8 32 8 3

  const int *p = &values[0];   // reading yes, writing no; p can point elsewhere
  int *const q = &values[0];   // the address is fixed, writing is allowed
  *q = 10;
  printf("*p = %d, *q = %d\n", *p, *q);   // 10 10
#ifdef CONST_WRITE
  *p = 5;                      // error: cannot write through const int *
#endif
#ifdef Q_REPOINT
  q = &values[1];              // error: cannot assign to a const pointer
#endif

  typedef int row_t[4];
  row_t rows[3];               // rows is int[3][4]
  typedef int *int_ptr;
  int_ptr x, y;                // both are pointers
  printf("sizeof: rows=%zu rows[0]=%zu x=%zu y=%zu\n",
         sizeof rows, sizeof rows[0], sizeof x, sizeof y);   // 48 16 8 8

  int (*g)(int, int) = add;             // g: pointer to a function (int, int) -> int
  int (*h[2])(int, int) = {add, sub};   // h: array of 2 such pointers
  printf("g(7,2) = %d, h[0](7,2) = %d, h[1](7,2) = %d\n", g(7, 2), h[0](7, 2), h[1](7, 2));  // 9 9 5
  return 0;
}
