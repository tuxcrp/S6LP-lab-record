#ifndef UTIL_H
#define UTIL_H

#include <stdbool.h>

bool is_ident_start_char(char ch);
bool is_ident_char(char ch);
bool is_operator_char(char ch);
bool is_symbol_char(char ch);
bool is_string_char(char ch);
bool is_keyword(const char *word);

#endif
