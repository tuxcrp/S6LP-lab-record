#include "cleaner.h"

#include <stdio.h>

int main(int argc, char **argv) {
  printf("============\n");

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <input.c>\n", argv[0]);
    return 1;
  }

  FILE *input = fopen(argv[1], "r");
  if (input == NULL) {
    perror(argv[1]);
    return 1;
  }

  int result = clean_c_file(input, stdout);
  if (fclose(input) != 0)
    result = -1;
  if (result != 0) {
    perror("cleaner");
    return 1;
  }

  printf("============\n");
  return 0;
}
