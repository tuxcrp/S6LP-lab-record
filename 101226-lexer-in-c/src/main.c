#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "scan.h"
#include "util.h"

static void run_lexer(const char *src) {
  LexerState state = STATE_START;
  int pos = 0;

  if (DEBUG)
    printf("source: \n\x1b[33m%s\x1b[0m\n", src);

  printf("Lexer Started.\n");

  while (state != STATE_DONE) {
    char ch = src[pos];
    if (DEBUG)
      printf("\ncurrent ch: %c\n", ch);

    switch (state) {
    case STATE_START:
      if (DEBUG)
        printf("state: \x1b[32mstart\x1b[0m\n");
      if (ch == '\0') {
        state = STATE_DONE;
        if (DEBUG)
          printf("state: \x1b[32mdone\x1b[0m\n");
      } else if (isspace(ch)) {
        pos++;
      } else if (is_ident_start_char(ch)) {
        state = STATE_IDENT_OR_KW;
      } else if (isdigit(ch)) {
        state = STATE_NUMBER;
      } else if (is_operator_char(ch)) {
        state = STATE_OPERATOR;
      } else if (is_string_char(ch)) {
        state = STATE_STRING;
      } else if (is_symbol_char(ch)) {
        state = STATE_SYMBOL;
      } else {
        printf("UNKNOWN: %c\n", ch);
        pos++;
      }
      break;

    case STATE_IDENT_OR_KW:
      if (DEBUG)
        printf("state: \x1b[32mident/kw\x1b[0m\n");

      scan_identifier_or_keyword(src, &pos);

      state = STATE_START;
      break;

    case STATE_NUMBER:
      if (DEBUG)
        printf("state: \x1b[32mnumber\x1b[0m\n");
      scan_number(src, &pos);
      state = STATE_START;
      break;

    case STATE_OPERATOR:
      if (DEBUG)
        printf("state: \x1b[32moperator\x1b[0m\n");
      scan_operator(src, &pos);
      state = STATE_START;
      break;

    case STATE_STRING:
      if (DEBUG)
        printf("state: \x1b[32mstring\x1b[0m\n");
      scan_string(src, &pos);
      state = STATE_START;
      break;

    case STATE_SYMBOL:
      if (DEBUG)
        printf("state: \x1b[32msymbol\x1b[0m\n");
      scan_symbol(src, &pos);
      state = STATE_START;
      break;

    case STATE_DONE:
      break;
    }
  }
}

int main(void) {
  printf("============\n");
  FILE *fptr = fopen("test/program.c", "r");

  if (fptr == NULL) {
    printf("\x1b[31mError opening file.\x1b[0m");
    return 1;
  }

  char code[CHUNK_SIZE];
  int bytes_read;

  while ((bytes_read = fread(code, 1, sizeof(code) - 1, fptr)) > 0) {
    code[bytes_read] = '\0';
    run_lexer(code);
  }

  fclose(fptr);
  printf("============\n");
  return 0;
}
