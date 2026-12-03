// RUN-1: clang -Wall -Wextra 04-mini-printf.c -o mp4 && ./mp4
// RUN-2: clang -Wall -Wextra -Werror 04-mini-printf.c -o mp4w   // the build stops on the last three printf calls
// printf counts its arguments and picks their types from the format string, not from the call.
// Extra arguments are evaluated and ignored; a missing argument or a type mismatch is UB.

#include <stdarg.h>
#include <stdio.h>

void mini_printf(const char *f, ...) {
  va_list ap;
  va_start(ap, f);
  for (; *f; ++f) {
    if (*f != '%') { putchar((unsigned char)*f); continue; }
    if (!*++f) break;                     // a trailing % has nothing after it
    if (*f == 'd') printf("%d", va_arg(ap, int));   // %d consumes exactly one int
    else if (*f == '%') putchar('%');
  }
  va_end(ap);
}

void log_msg(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vprintf(fmt, ap);         // the v-form takes a va_list; the format decides what to read
  va_end(ap);
}

int side(void) { puts("[the argument was evaluated]"); return 9; }

int main(void) {
  mini_printf("%d%%\n", 75);          // 75%
  log_msg("log: %d\n", 42);           // log: 42

  mini_printf("extra: %d %d\n", 1, 2, side());   // observed "1 2": side() runs, its 9 is never read
  mini_printf("missing: %d %d\n", 1);            // UB: the second %d reads a value nobody passed
  mini_printf("type: %d\n", 100000000000L);       // UB: %d takes 4 bytes of an 8-byte long — 1215752192
  return 0;
}
