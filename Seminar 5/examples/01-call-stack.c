// RUN-1: clang -g -O0 01-call-stack.c -o cs1 && ./cs1
// RUN-2: gdb -batch -ex 'break *f' -ex run -ex 'info registers rdi rsi rdx rcx r8 r9' -ex 'x/16xb $rsp' ./cs1
// RUN-3: gdb -batch -ex 'break fact if n == 0' -ex run -ex bt -ex 'print n' -ex 'frame 1' -ex 'print n' ./cs1
// On 32-bit x86 (cdecl) every argument goes on the stack, pushed right to left, and the
// caller frees them with add esp, N. This machine builds 64-bit code, System V AMD64 ABI:
// the first six int arguments go in rdi, rsi, rdx, rcx, r8, r9.
// The seventh is pushed on the stack. At the first instruction of f, rsp points at the
// return address (8 bytes), so the seventh argument sits at rsp + 8.
// gdb prints a=0 b=0 ... at the breakpoint: the frame is not built yet, so the arguments
// are not readable. info registers shows the real values that the call left behind.

#include <stdio.h>

int f(int a, int b, int c, int d, int e, int g, int h) {
  int tmp = a + b;            // tmp lives in the frame of f and dies at the return
  return tmp + c + d + e + g + h;
}

int fact(int n) {
  if (n == 0)
    return 1;
  return n * fact(n - 1);     // every call gets its own frame with its own n
}

int main(void) {
  printf("f(1,2,3,4,5,6,7) = %d\n", f(1, 2, 3, 4, 5, 6, 7));   // 28
  printf("fact(3) = %d\n", fact(3));                           // 6
  return 0;
}
