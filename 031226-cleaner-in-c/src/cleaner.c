#include "cleaner.h"

#include <ctype.h>

#define LINE_SIZE 4096

// this is a comment that is meant to be removed
int clean_c_file(FILE *input, FILE *output) {
  char line[LINE_SIZE];
  unsigned long line_number = 0;
  int in_block_comment = 0;
  char quote = '\0';
  int escaped = 0;

  while (fgets(line, sizeof(line), input) != NULL) {
    int length = 0;
    int space = 0;

    // Tiny spaces, please line up in an orderly fashion.
    for (int i = 0; line[i] != '\0'; i++) {
      if (in_block_comment) {
        if (line[i] == '*' && line[i + 1] == '/') {
          in_block_comment = 0;
          i++;
          space = length > 0;
        }
        continue;
      }

      if (quote != '\0') {
        line[length++] = line[i];
        if (escaped)
          escaped = 0;
        else if (line[i] == '\\')
          escaped = 1;
        else if (line[i] == quote)
          quote = '\0';
        continue;
      }

      if (line[i] == '/' && line[i + 1] == '/')
        break;
      if (line[i] == '/' && line[i + 1] == '*') {
        in_block_comment = 1;
        space = length > 0;
        i++;
        continue;
      }

      if (line[i] == '"' || line[i] == '\'') {
        if (space && length > 0)
          line[length++] = ' ';
        space = 0;
        quote = line[i];
        line[length++] = line[i];
      } else if (isspace((unsigned char)line[i])) {
        if (length > 0)
          space = 1;
      } else {
        if (space && length > 0)
          line[length++] = ' ';
        space = 0;
        line[length++] = line[i];
      }
    }

    // It promised not to tell anyone I forgot my semicolon.
    line[length] = '\0';

    // Numbering lines

    if (length > 0 && fprintf(output, "%4lu | %s\n", ++line_number, line) < 0)
      return -1;
  }

  return ferror(input) ? -1 : 0;
}
