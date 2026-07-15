%{
#include "lib.h"
#include "corec.tab.h"
#include <stdio.h>
#include <string.h>

int countn = 0;

%}
%option yylineno







%%

"Main"            { return Main; }
"prog"            { return PROGRAMME; }
"def"             { return DEF; }
"Rec:"            { return REC_COLON; }
"Loc:"            { return LOC_COLON; }
"Dom:"            { return DOM_COLON; }
"in:"             { return IN_COLON; }
"in"              { return IN; }
"out:"            { return OUT_COLON; }
"inout:"          { return INOUT_COLON; }
"read"            { return READ; }
"print"           { return PRINT; }
"printstr"        { return PRINTSTR; }
"%"               { return PERCENT; }
"["               { return LBRACK; }
"]"               { return RBRACK; }
"{"               { return LBRACE; }
"}"               { return RBRACE; }
"("               { return LPAREN; }
")"               { return RPAREN; }
","               { return COMMA; }
";"               { return SEMICOLON; }
":"               { return COLON; }
"="               { return ASSIGN; }
"=="              { return EQ; }
"<="              { return LE; }
">="              { return GE; }
"<"               { return LT; }
">"               { return GT; }
"+"               { return PLUS; }
"-"               { return MINUS; }
"*"               { return TIMES; }
"/"               { return DIVIDE; }
"?"               { return QUESTION; }
".."              { return DOTDOT; }

"/*"[^*]*"*"([^/]*"/")? { /* Ignorer les commentaires multi-lignes */ }
"//".* { /* Ignorer les commentaires sur une ligne */ }


[0-9a-zA-Z_]*[a-zA-Z][0-9a-zA-Z_]* {strcpy(yylval.strval, yytext); return ID;}
[0-9]+            { yylval.entier = atoi(yytext); return ENTIER; }
[0-9]+\.[0-9]+    { yylval.flottant = atof(yytext); return FLOTTANT; }
\"[^\"]*\"        {strcpy(yylval.strval, yytext); return CHAINE; }



[\n] { countn++; }

[[:space:]]  { /* Ignorer les espaces, tabulations et retours à la ligne */ }

.                 { printf("Unknown character: %s\n", yytext); }

%%



int yywrap() {
    return 1;
}

