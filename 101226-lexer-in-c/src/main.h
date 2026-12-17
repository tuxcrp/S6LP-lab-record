#ifndef MAIN_H
#define MAIN_H
#define MAX_LEXEME_LEN 128
#define CHUNK_SIZE 1024
#define DEBUG false

typedef enum {
  STATE_START,
  STATE_IDENT_OR_KW,
  STATE_NUMBER,
  STATE_OPERATOR,
  STATE_DONE,
  STATE_STRING,
  STATE_SYMBOL
} LexerState;

typedef enum { IDENT_START, IDENT_INSIDE, IDENT_END } IdentifierState;
typedef enum { STRING_START, STRING_INSIDE, STRING_END } StringState;

#endif
