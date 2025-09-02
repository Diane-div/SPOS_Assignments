%{
#include "infix.tab.h"
%}

%%
[ \t]+          ;                // Ignore spaces and tabs
\n              { return '\n'; } // Return newline as token
[0-9]+          { return NUM; }  // Return NUM token for numbers
[a-zA-Z][a-zA-Z0-9]*   { return ID; }   // Identifiers
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MUL; }
"/"             { return DIV; }
"("             { return LPAREN; }
")"             { return RPAREN; }
.               { printf("Invalid character: %s\n", yytext); return INVALID; }
%%

int yywrap() {
    return 1;
}
