%option noyywrap yylineno noinput nounput
%x COMENTARIO

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

static int linha_comentario;

static void emitir(const char *token) {
    printf("LINHA %d | %s | %s\n",
           yylineno, token, yytext);
}

static void erro_lexico(const char *lexema, int linha) {
    fprintf(stderr,
            "ERRO LEXICO: ``%s''  - LINHA: %d\n",
            lexema, linha);
    exit(EXIT_FAILURE);
}
%}

ID  [a-zA-Z]+
NUM [0-9]+





%%

[ \t\r\f\v]+       { /* Ignora espacos. */ }
\n                 { /* Linha contada pelo yylineno. */ }

"/*" {
    linha_comentario = yylineno;
    BEGIN(COMENTARIO);
}

<COMENTARIO>"*/"    { BEGIN(INITIAL); }
<COMENTARIO>[^*\n]+ { /* Ignora texto. */ }
<COMENTARIO>"*"     { /* Ignora asterisco isolado. */ }
<COMENTARIO>\n      { /* Continua contando linhas. */ }

<COMENTARIO><<EOF>> {
    erro_lexico("/*", linha_comentario);
}

"else"   { emitir("T_ELSE"); return T_ELSE; }
"if"     { emitir("T_IF"); return T_IF; }
"int"    { emitir("T_INT"); return T_INT; }
"return" { emitir("T_RETURN"); return T_RETURN; }
"void"   { emitir("T_VOID"); return T_VOID; }
"while"  { emitir("T_WHILE"); return T_WHILE; }

{ID}     { emitir("T_ID"); yylval.nome = strdup(yytext); return T_ID; }
{NUM}    { emitir("T_NUM"); yylval.num = atoi(yytext); return T_NUM; }

"<=" { emitir("T_MENOR_IGUAL"); return T_MENOR_IGUAL; }
">=" { emitir("T_MAIOR_IGUAL"); return T_MAIOR_IGUAL; }
"==" { emitir("T_IGUAL"); return T_IGUAL; }
"!=" { emitir("T_DIFERENTE"); return T_DIFERENTE; }

"<"  { emitir("T_MENOR"); return T_MENOR; }
">"  { emitir("T_MAIOR"); return T_MAIOR; }
"="  { emitir("T_ATRIB"); return T_ATRIB; }
"+"  { emitir("T_MAIS"); return T_MAIS; }
"-"  { emitir("T_MENOS"); return T_MENOS; }
"*"  { emitir("T_MULT"); return T_MULT; }
"/"  { emitir("T_DIV"); return T_DIV; }

";"  { emitir("T_PV"); return T_PV; }
","  { emitir("T_VIRGULA"); return T_VIRGULA; }
"("  { emitir("T_ABRE_PAR"); return T_ABRE_PAR; }
")"  { emitir("T_FECHA_PAR"); return T_FECHA_PAR; }
"["  { emitir("T_ABRE_COL"); return T_ABRE_COL; }
"]"  { emitir("T_FECHA_COL"); return T_FECHA_COL; }
"{"  { emitir("T_ABRE_CHAVE"); return T_ABRE_CHAVE; }
"}"  { emitir("T_FECHA_CHAVE"); return T_FECHA_CHAVE; }

. {
    erro_lexico(yytext, yylineno);
}

%%
