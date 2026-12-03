// RUN-1: clang -Wall -Wextra 03-varargs.c -o va3 && ./va3
// RUN-2: clang -Wall -Wextra -DTOO_MANY 03-varargs.c -o va3tm && ./va3tm
// RUN-3: gcc -Wall -Wextra -DTOO_MANY 03-varargs.c -o va3tmg && ./va3tmg
// The function knows how many to read only from n, and va_arg needs the type to read with.
// Promotions happen on the way in: float arrives as double, char and short as int.

#include <stdarg.h>
#include <stdio.h>

int sum(int n, ...) {
  va_list ap;
  va_start(ap, n);            // start after the last named parameter
  int s = 0;
  for (int i = 0; i < n; i++)
    s += va_arg(ap, int);     // read one int and move forward
  va_end(ap);
  return s;
}

int main(void) {
  printf("sum(3, 10, 20, 30) = %d\n", sum(3, 10, 20, 30));   // 60
  printf("sum(2, 10, 20, 30) = %d   // n = 2: 30 is never read\n", sum(2, 10, 20, 30));  // 30
#ifdef TOO_MANY
  printf("sum(3, 10, 20) = %d   // UB: the third reading finds no argument\n", sum(3, 10, 20));
  // observed here: the missing slot reads as 0, so the sum stays 30
#endif
  printf("sum(2, 'A', (short)7) = %d   // promoted to int: 65 + 7\n", sum(2, 'A', (short)7));  // 72
  printf("sum(1, 1.5) = %d   // UB: a float arrives as double, reading int gives garbage\n",
         sum(1, 1.5));                                        // a different number on every run
  return 0;
}
