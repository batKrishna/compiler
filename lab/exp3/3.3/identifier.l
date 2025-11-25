%{
#include "y.tab.h"
%}

%%

[a-zA-Z][a-zA-Z0-9]*    return IDENTIFIER;
[ \t\n]+                ;     // Ignore whitespace
.                       return yytext[0];   // Return other characters

%%

// Fix yywrap error
int yywrap() {
    return 1;
}

