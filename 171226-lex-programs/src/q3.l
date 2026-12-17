email [a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}

%option noyywrap

%%

{email} { printf("Found email: %s\n", yytext); }
.|\n { /*ignore*/ }

%%


int main() {
  printf("=============\n");
  FILE *f = fopen("test/input3.txt", "r");

  if (!f) {
    perror("Failed to open test/input3.txt");
    return 1;
  }

  yyin = f;
  yylex();
  fclose(f);

  printf("=============\n");
  return 0;
}
