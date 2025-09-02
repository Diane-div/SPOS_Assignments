%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
int yylex(void);
%}

%token ID NUM
%token PLUS MINUS MUL DIV
%token LPAREN RPAREN
%token INVALID

%%

input:
      /* empty */
    | input line
    ;

line:
      expression '\n'       { printf("Input is a valid infix expression.\n"); }
    | error '\n'           { yyerror("Invalid expression"); yyerrok; }
    ;

expression:
      expression PLUS expression
    | expression MINUS expression
    | expression MUL expression
    | expression DIV expression
    | LPAREN expression RPAREN
    | ID
    | NUM
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main() {
    printf("Enter infix expressions (Ctrl+D to exit):\n");
    yyparse();
    return 0;
}
