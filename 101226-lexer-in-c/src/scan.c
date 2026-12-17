#include "scan.h"
#include "main.h"
#include "util.h"
#include <ctype.h>
#include <stdio.h>

void scan_identifier_or_keyword(const char *src, int *pos) {
  IdentifierState id_state = IDENT_START;
  char buffer[MAX_LEXEME_LEN];
  int len = 0;

  while (id_state != IDENT_END) {
    char ch = src[*pos];

    switch (id_state) {
    case IDENT_START:
      if (is_ident_start_char(ch) && len < MAX_LEXEME_LEN - 1) {
        buffer[len++] = ch;
        (*pos)++;
        id_state = IDENT_INSIDE;
      } else {
        id_state = IDENT_END;
      }
      break;

    case IDENT_INSIDE:
      if (is_ident_char(ch) && len < MAX_LEXEME_LEN - 1) {
        buffer[len++] = ch;
        (*pos)++;
      } else {
        id_state = IDENT_END;
      }
      break;

    case IDENT_END:
      break;
    }
  }

  buffer[len] = '\0';

  if (len > 0) {
    if (is_keyword(buffer)) {
      printf("%-6s:   %s\n", "KEYWRD", buffer);
    } else {
      printf("%-6s:   %s\n", "IDENT", buffer);
    }
  }
}

void scan_number(const char *src, int *pos) {
  char buffer[MAX_LEXEME_LEN];
  int len = 0;
  bool seen_dot = false;

  while (src[*pos] != '\0') {
    char ch = src[*pos];
    if (isdigit((unsigned char)ch) && len < MAX_LEXEME_LEN - 1) {
      buffer[len++] = ch;
      (*pos)++;
    } else if (ch == '.' && !seen_dot &&
               isdigit((unsigned char)src[*pos + 1]) &&
               len < MAX_LEXEME_LEN - 1) {
      seen_dot = true;
      buffer[len++] = ch;
      (*pos)++;
    } else {
      break;
    }
  }

  buffer[len] = '\0';
  if (len > 0) {
    printf("%-6s:   %s\n", "NUMBER", buffer);
  }
}

void scan_operator(const char *src, int *pos) {
  char ch = src[*pos];
  char next = src[*pos + 1];
  char op[3] = {0};

  if ((ch == '=' && next == '=') || (ch == '!' && next == '=') ||
      (ch == '<' && next == '=') || (ch == '>' && next == '=') ||
      (ch == '&' && next == '&') || (ch == '|' && next == '|') ||
      (ch == '+' && next == '+') || (ch == '-' && next == '-') ||
      (ch == '+' && next == '=') || (ch == '-' && next == '=') ||
      (ch == '*' && next == '=') || (ch == '/' && next == '=')) {
    op[0] = ch;
    op[1] = next;
    *pos += 2;
  } else {
    op[0] = ch;
    (*pos)++;
  }

  if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%') {
    printf("%-6s:   %s\n", "ART-OP", op);
  } else if (ch == '<' || ch == '>' ||
             ((ch == '=' || ch == '!') && next == '=') ) {
    printf("%-6s:   %s\n", "REL-OP", op);
  } else {
    printf("%-6s:   %s\n", "OP", op);
  }
}

void scan_symbol(const char *src, int *pos) {
  char ch = src[*pos];
  (*pos)++;
  printf("%-6s:   %c\n", "SYMBOL", ch);
}

void scan_string(const char *src, int *pos) {
  StringState s_state = STRING_START;
  char buffer[MAX_LEXEME_LEN];
  int len = 0;

  while (s_state != STRING_END) {
    char ch = src[*pos];

    switch (s_state) {
    case STRING_START:
      if (ch == '"' && len < MAX_LEXEME_LEN - 1) {
        (*pos)++;
        s_state = STRING_INSIDE;
      } else {
        s_state = STRING_END;
      }
      break;

    case STRING_INSIDE:
      if (ch != '"' && len < MAX_LEXEME_LEN - 1) {
        buffer[len++] = ch;
        (*pos)++;
      } else {
        (*pos)++;
        s_state = STRING_END;
      }
      break;

    case STRING_END:
      break;
    }
  }

  buffer[len] = '\0';

  printf("%-6s:   \"%s\"\n", "STRING", buffer);
}
