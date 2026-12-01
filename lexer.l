%option noyywrap yylineno noinput nounput never-interactive
%x COMENTARIO

%{
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include "parser.tab.h"
#include "util.h"

/* Os tokens da C- nao contêm quebras de linha; comentarios sao descartados. */
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = yylineno; \
                       yylloc.first_column = yylloc.last_column = 1;

static int linha_comentario;

static void erro_lexico(const char *lexema, int linha) {
    fprintf(stderr, "ERRO LEXICO: ``%s'' - LINHA: %d\n", lexema, linha);
    exit(EXIT_FAILURE);
}
%}

ID  [a-zA-Z_][a-zA-Z_0-9]*
NUM [0-9]+

%%

[ \t\r\f\v]+       { /* Ignora espacos. */ }
\n                  { /* yylineno conta as linhas automaticamente. */ }

"/*"                { linha_comentario = yylineno; BEGIN(COMENTARIO); }
<COMENTARIO>"*/"    { BEGIN(INITIAL); }
<COMENTARIO>[^*\n]+ { /* Ignora texto. */ }
<COMENTARIO>"*"     { /* Ignora asterisco isolado. */ }
<COMENTARIO>\n      { /* Continua contando linhas. */ }
<COMENTARIO><<EOF>> { erro_lexico("/*", linha_comentario); }

"//"[^\r\n]*       { /* Ignora ate o fim da linha, sem mudar de estado. */ }

"else"   { return T_ELSE; }
"if"     { return T_IF; }
"int"    { return T_INT; }
"return" { return T_RETURN; }
"void"   { return T_VOID; }
"while"  { return T_WHILE; }

{ID}     { yylval.nome = copiarTexto(yytext); return T_ID; }
{NUM}    {
    long valor;
    errno = 0;
    valor = strtol(yytext, NULL, 10);
    if (errno == ERANGE || valor > INT_MAX) erro_lexico(yytext, yylineno);
    yylval.num = (int)valor;
    return T_NUM;
}

    /* Letras misturadas com numeros ou '_' nao formam um ID da C- original. */
[a-zA-Z0-9_]+ { erro_lexico(yytext, yylineno); }

"<=" { return T_MENOR_IGUAL; }
">=" { return T_MAIOR_IGUAL; }
"==" { return T_IGUAL; }
"!=" { return T_DIFERENTE; }
"<"  { return T_MENOR; }
">"  { return T_MAIOR; }
"="  { return T_ATRIB; }
"+"  { return T_MAIS; }
"-"  { return T_MENOS; }
"*"  { return T_MULT; }
"/"  { return T_DIV; }
";"  { return T_PV; }
","  { return T_VIRGULA; }
"("  { return T_ABRE_PAR; }
")"  { return T_FECHA_PAR; }
"["  { return T_ABRE_COL; }
"]"  { return T_FECHA_COL; }
"{"  { return T_ABRE_CHAVE; }
"}"  { return T_FECHA_CHAVE; }

. { erro_lexico(yytext, yylineno); }

%%
