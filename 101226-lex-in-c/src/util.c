#include <ctype.h>
#include <stdbool.h>
#include <string.h>

static const char *KEYWORDS[] = {"int",      "float",  "char",   "double",
                                 "void",     "if",     "else",   "for",
                                 "while",    "do",     "return", "break",
                                 "continue", "switch", "case",   "default"};

bool is_ident_start_char(char ch) { return isalpha(ch) || ch == '_'; }

bool is_ident_char(char ch) { return isalnum((unsigned char)ch) || ch == '_'; }

bool is_operator_char(char ch) { return strchr("+-*/=<>!&|%", ch) != NULL; }

bool is_symbol_char(char ch) { return strchr("(){}[];,", ch) != NULL; }

bool is_string_char(char ch) { return ch == '"'; }

bool is_keyword(const char *word) {
  size_t count = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);
  for (size_t i = 0; i < count; i++) {
    if (strcmp(word, KEYWORDS[i]) == 0) {
      return true;
    }
  }
  return false;
}
