%{
#include <stdio.h>
#include <stdlib.h>

extern char *yytext;     // Declare yytext from Lex
int yylex(void);         // Declare yylex
void yyerror(const char *s); // Error handler
%}

%token IDENTIFIER

%%

input:
    IDENTIFIER { printf("Valid identifier: %s\n", yytext); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Syntax error: %s\n", s);
}

int main() {
    printf("Enter an identifier:\n");
    yyparse();
    return 0;
}

