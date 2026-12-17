%{
  #include <stdio.h>
  int vc = 0;
  int dc = 0;
  int cc = 0;
  int sc = 0;
%}

%option noyywrap

%%

[0-9]                       { dc++; }
[AaEeIiOoUu]                { vc++; }
[A-Za-z]                    { cc++; }
[\{\}\[\]\|\;\:\"\'\.\,]    { sc++; }
.|\n                        { /* ignore */ }

%%

int main() {
  printf("=============\n");
  FILE *f = fopen("test/input2.txt", "r");

  if (!f) {
    perror("Failed to open test/input2.txt");
    return 1;
  }

  yyin = f;
  yylex();
  fclose(f);

  printf("Vowel: %d\nConsonant: %d\nDigit: %d\nSymbol: %d\n", vc, cc, dc, sc);
  printf("=============\n");
  return 0;
}
