%{
#include <stdio.h>
#include <stdlib.h>
%}

KEYWORD     int|float|if|else|for|while|return|void|char|double|break|continue
IDENTIFIER  [a-zA-Z_][a-zA-Z0-9_]*
NUMBER      [0-9]+(\.[0-9]+)?
OPERATOR    \+|\-|\*|\/|\=|\+=|\-=|\*=|\/=|==|!=|<=|>=|<|>
SPECIAL_SYMBOLS [\;\,\(\)\{\}\[\]]
WHITESPACE  [ \t\n]+
COMMENT     (\/\/[^\n]*|\/\*([^*]|\*+[^*/])*\*+\/)

%%

{KEYWORD}       { printf("Keyword: %s\n", yytext); }
{IDENTIFIER}    { printf("Identifier: %s\n", yytext); }
{NUMBER}        { printf("Number: %s\n", yytext); }
{OPERATOR}      { printf("Operator: %s\n", yytext); }
{SPECIAL_SYMBOLS}   { printf("Special_symbols: %s\n", yytext); }
{COMMENT}       ;  /* Ignore comments */
{WHITESPACE}    ;  /* Ignore whitespace */
"#".*           { printf("Preprocessor directive: %s\n", yytext); }
.               { printf("Unknown token: %s\n", yytext); }

%%

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    yyin = file; 
    yylex();
    fclose(file);

    return 0;
}

int yywrap(void) {
    return 1;
}
