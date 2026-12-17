digit [0-9]
integer {digit}*
float {digit}*\.{digit}+
operator [\+\=\-\/\*]

%option noyywrap

%%

{float} { printf("%s is a float.\n", yytext); }
{integer} { printf("%s is a integer.\n", yytext); }
{operator} { printf("%s is a operator.\n", yytext); }
.|\n { /* ignore */ }

%%

int main() {
  printf("=============\n");
  FILE *f = fopen("test/input1.txt", "r");

  if (!f) {
    perror("Failed to open test/input1.txt");
    return 1;
  }

  yyin = f;
  yylex();
  fclose(f);

  printf("=============\n");
  return 0;
}
