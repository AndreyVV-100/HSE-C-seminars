// RUN-1: clang -Wall -Wextra 07-args.c -o b7 && ./b7 hello.c -o hello
// RUN-2: ./b7 "hello world.c"   // quotes group words into one argument
// main can receive arguments: argc is their count, argv is an array of strings.
// argv[0] is the program name, argv[argc] is NULL.

#include <stdio.h>

int main(int argc, char *argv[]) {
  printf("argc = %d\n", argc);

  for (int i = 0; i < argc; i++)
    printf("argv[%d] = <%s>\n", i, argv[i]);

  if (argv[argc] == NULL)
    puts("argv[argc] == NULL: the end of the array");

  return 0;
}
