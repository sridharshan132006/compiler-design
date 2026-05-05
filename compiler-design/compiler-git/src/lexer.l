%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int line_num = 1;
%}

%%

[ \t]+          { /* skip whitespace */ }
\n              { line_num++; }

"int"           { return INT; }
"float"         { return FLOAT; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"return"        { return RETURN; }
"print"         { return PRINT; }
"func"          { return FUNC; }

[0-9]+\.[0-9]+ { yylval.fval = atof(yytext); return FLOAT_LIT; }
[0-9]+          { yylval.ival = atoi(yytext); return INT_LIT; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.sval = strdup(yytext); return ID; }

"=="            { return EQ; }
"!="            { return NEQ; }
"<="            { return LEQ; }
">="            { return GEQ; }
"<"             { return LT; }
">"             { return GT; }
"="             { return ASSIGN; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MUL; }
"/"             { return DIV; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
";"             { return SEMI; }
","             { return COMMA; }

"//".*          { /* single line comment */ }

.               { fprintf(stderr, "Unknown character '%s' at line %d\n", yytext, line_num); }

%%

int yywrap() { return 1; }
