%option noyywrap yylineno noinput nounput
%x COMENTARIO

%{
#include <stdio.h>
#include <stdlib.h>

static int linha_comentario;

static void emitir(const char *token) {
    printf("LINHA %d | %s | %s\n",
           yylineno, token, yytext);
}

static void erro_lexico(const char *lexema, int linha) {
    fprintf(stderr,
            "ERRO LEXICO: \"%s\" - LINHA: %d\n",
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

"else"   { emitir("T_ELSE"); }
"if"     { emitir("T_IF"); }
"int"    { emitir("T_INT"); }
"return" { emitir("T_RETURN"); }
"void"   { emitir("T_VOID"); }
"while"  { emitir("T_WHILE"); }

{ID}     { emitir("T_ID"); }
{NUM}    { emitir("T_NUM"); }

"<=" { emitir("T_MENOR_IGUAL"); }
">=" { emitir("T_MAIOR_IGUAL"); }
"==" { emitir("T_IGUAL"); }
"!=" { emitir("T_DIFERENTE"); }

"<"  { emitir("T_MENOR"); }
">"  { emitir("T_MAIOR"); }
"="  { emitir("T_ATRIB"); }
"+"  { emitir("T_MAIS"); }
"-"  { emitir("T_MENOS"); }
"*"  { emitir("T_MULT"); }
"/"  { emitir("T_DIV"); }

";"  { emitir("T_PV"); }
","  { emitir("T_VIRGULA"); }
"("  { emitir("T_ABRE_PAR"); }
")"  { emitir("T_FECHA_PAR"); }
"["  { emitir("T_ABRE_COL"); }
"]"  { emitir("T_FECHA_COL"); }
"{"  { emitir("T_ABRE_CHAVE"); }
"}"  { emitir("T_FECHA_CHAVE"); }

. {
    erro_lexico(yytext, yylineno);
}

%%

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s arquivo.cm\n", argv[0]);
        return EXIT_FAILURE;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL) {
        perror("Erro ao abrir arquivo");
        return EXIT_FAILURE;
    }

    yylex();

    fclose(yyin);
    return EXIT_SUCCESS;
}