%{
#include <stdio.h>

int space_count = 0;
int tab_count = 0;
int special_char_count = 0;
%}

%%

[ ]                   { space_count++; }
\t                    { tab_count++; }
[^a-zA-Z0-9 \t\n]     { special_char_count++; }
.                     ; 
%%

int main(int argc, char *argv[]) {
    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            perror("Error opening file");
            return 1;
        }
        yyin = file;
    }

    yylex();

    printf("Spaces: %d\n", space_count);
    printf("Tabs: %d\n", tab_count);
    printf("Special Characters: %d\n", special_char_count);
    return 0;
}

int yywrap() {
    return 1;
}

