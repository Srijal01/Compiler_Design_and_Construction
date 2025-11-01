/*Implement a lexical analyzer using the LEX tool for arithmetic expressions.*/
%{
#include <stdio.h>
#include <stdlib.h>
%}

/* Regular Definitions */
DIGIT       [0-9]
ID          [a-zA-Z_][a-zA-Z0-9_]*

%%

{DIGIT}+                { printf("NUMBER(%s)\n", yytext); }
{ID}                    { printf("IDENTIFIER(%s)\n", yytext); }

"+"                     { printf("PLUS\n"); }
"-"                     { printf("MINUS\n"); }
"*"                     { printf("MULTIPLY\n"); }
"/"                     { printf("DIVIDE\n"); }
"("                     { printf("LPAREN\n"); }
")"                     { printf("RPAREN\n"); }

[ \t\n]+                ;   /* Ignore whitespace */

.                       { printf("UNKNOWN(%s)\n", yytext); }

%%

int main(void) {
    printf("Enter an arithmetic expression:\n");
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}
