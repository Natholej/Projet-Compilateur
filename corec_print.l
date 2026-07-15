%{
#include "lib.h"
//#include "corec.tab.h"
#include <stdio.h>
#include <string.h>

int countn = 0;

union {
    char* string;
    int integer;
    double floating;
} yylval;

%}
%option yylineno

%%

"Main"            { printf("Token: Main\n"); }
"prog"            { printf("Token: prog\n"); }
"def"             { printf("Token: def\n"); }
"Rec:"            { printf("Token: Rec:\n"); }
"Loc:"            { printf("Token: Loc:\n"); }
"Dom:"            { printf("Token: Dom:\n"); }
"in:"             { printf("Token: in:\n"); }
"in"              { printf("Token: in\n"); }
"out:"            { printf("Token: out:\n"); }
"inout:"          { printf("Token: inout:\n"); }
"read"            { printf("Token: read\n"); }
"print"           { printf("Token: print\n"); }
"printstr"        { printf("Token: printstr\n"); }
"%"               { printf("Token: %%\n"); }
"["               { printf("Token: [\n"); }
"]"               { printf("Token: ]\n"); }
"{"               { printf("Token: {\n"); }
"}"               { printf("Token: }\n"); }
"("               { printf("Token: (\n"); }
")"               { printf("Token: )\n"); }
","               { printf("Token: ,\n"); }
";"               { printf("Token: ;\n"); }
":"               { printf("Token: :\n"); }
"="               { printf("Token: =\n"); }
"=="              { printf("Token: ==\n"); }
"<="              { printf("Token: <=\n"); }
">="              { printf("Token: >=\n"); }
"<"               { printf("Token: <\n"); }
">"               { printf("Token: >\n"); }
"+"               { printf("Token: +\n"); }
"-"               { printf("Token: -\n"); }
"*"               { printf("Token: *\n"); }
"/"               { printf("Token: /\n"); }
"?"               { printf("Token: ?\n"); }
".."              { printf("Token: ..\n"); }

"/*"[^*]*"*"([^/]*"/")? { /* Ignorer les commentaires multi-lignes */ }
"//".* { /* Ignorer les commentaires sur une ligne */ }


[0-9a-zA-Z_]*[a-zA-Z][0-9a-zA-Z_]* { yylval.string = strdup(yytext); printf("Token: ID (%s)\n", yytext); }
[0-9]+            { yylval.string = strdup(yytext); printf("Token: ENTIER (%s)\n", yytext); }
[0-9]+\.[0-9]+    { yylval.string = strdup(yytext); printf("Token: FLOTTANT (%s)\n", yytext); }
\"[^\"]*\"        { yylval.string = strdup(yytext); printf("Token: CHAINE (%s)\n", yytext); }



[\n] { countn++; }

[[:space:]]  { /* Ignorer les espaces, tabulations et retours à la ligne */ }

.                 { printf("Unknown character: %s\n", yytext); }

%%

int main(int argc, char *argv[]) {
    yylex();
    printf("Nombre de lignes analysées : %d\n", countn);
    return 0;
}

/*
int yywrap() {
    return 1;
}
*/
