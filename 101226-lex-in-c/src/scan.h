#ifndef SCAN_H
#define SCAN_H

void scan_identifier_or_keyword(const char *src, int *pos);
void scan_number(const char *src, int *pos);
void scan_operator(const char *src, int *pos);
void scan_string(const char *src, int *pos);
void scan_symbol(const char *str, int *pos);
#endif
