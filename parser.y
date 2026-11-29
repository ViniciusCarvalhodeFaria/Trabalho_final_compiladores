%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex(void);
void yyerror(const char *s);

extern FILE *yyin;
extern int yylineno;
extern char *yytext;
%}

%error-verbose

%union {
    int num;            /* valor de um T_NUM*/
    char *nome;         /* nome de um T_ID*/
    struct No *no;      /* no da AST*/
}

/* tokens: mesmos nomes do nomes_tokens.txt */
%token<num>  T_NUM "numero"
%token<nome> T_ID  "identificador"

%token T_INT "int" T_VOID "void" T_IF "if" T_ELSE "else" T_WHILE "while" T_RETURN "return"
%token T_MAIS "+" T_MENOS "-" T_MULT "*" T_DIV "/"
%token T_MENOR "<" T_MENOR_IGUAL "<=" T_MAIOR ">" T_MAIOR_IGUAL ">="
%token T_IGUAL "==" T_DIFERENTE "!=" T_ATRIB "="
%token T_PV ";" T_VIRGULA ","
%token T_ABRE_PAR "(" T_FECHA_PAR ")"
%token T_ABRE_COL "[" T_FECHA_COL "]"
%token T_ABRE_CHAVE "{" T_FECHA_CHAVE "}"

%nonassoc SEM_ELSE
%nonassoc T_ELSE

/*%type<no>*/

%start programa

%%
/* basicas do programa */

programa : lista_declaracao;

lista_declaracao: lista_declaracao declaracao | declaracao ; 

declaracao: declaracao_var | declaracao_fun;

declaracao_var: tipo T_ID T_PV | tipo T_ID T_ABRE_COL T_NUM T_FECHA_COL T_PV;

tipo: T_INT | T_VOID ;

/* funcoes */
declaracao_fun: tipo T_ID T_ABRE_PAR parametros T_FECHA_PAR bloco;

parametros: lista_parametros | T_VOID;

lista_parametros: lista_parametros T_VIRGULA parametro | parametro; 

parametro: tipo T_ID | tipo T_ID T_ABRE_COL T_FECHA_COL; 

bloco: T_ABRE_CHAVE declaracoes_locais lista_comandos T_FECHA_CHAVE;

declaracoes_locais: declaracoes_locais declaracao_var | /* vazio */;

lista_comandos: lista_comandos comando | /* vazio */;

/* comandos */

comando: comando_expressao | bloco | comando_if | comando_while | comando_return ;

comando_expressao: expressao T_PV | T_PV;

comando_if : T_IF T_ABRE_PAR expressao T_FECHA_PAR comando %prec SEM_ELSE | T_IF T_ABRE_PAR expressao T_FECHA_PAR comando T_ELSE comando;

comando_while: T_WHILE T_ABRE_PAR expressao T_FECHA_PAR comando;

comando_return: T_RETURN T_PV | T_RETURN expressao T_PV;

/* expressoes */

expressao: var T_ATRIB expressao | expressao_simples;

var: T_ID | T_ID T_ABRE_COL expressao T_FECHA_COL ;

expressao_simples: soma_expressao comparacao soma_expressao | soma_expressao;

comparacao: T_MAIOR | T_MENOR | T_MENOR_IGUAL | T_MAIOR_IGUAL | T_IGUAL | T_DIFERENTE;

soma_expressao: soma_expressao operador_sub_add termo | termo;

operador_sub_add: T_MAIS | T_MENOS;

termo: termo operador_mul_div fator | fator;

operador_mul_div: T_MULT | T_DIV;

fator: T_NUM | var | chamada | T_ABRE_PAR expressao T_FECHA_PAR;

chamada: T_ID T_ABRE_PAR argumentos T_FECHA_PAR ;

argumentos: lista_argumentos| /* vazio */;

lista_argumentos: lista_argumentos T_VIRGULA expressao| expressao;


%%

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 1; }
    }
    return yyparse();
}

void yyerror(const char *s) {
    char msg[512], *ines, *esp, *ou;

    strncpy(msg, s, sizeof msg - 1);    /* copia, para poder cortar */
    msg[sizeof msg - 1] = '\0';

    ines = strstr(msg, "unexpected ");
    if (ines == NULL) {                 /* outro tipo de erro */
        printf("ERRO SINTATICO: %s - LINHA: %d\n", s, yylineno);
        return;
    }

    esp = strstr(msg, ", expecting ");
    if (esp != NULL) {
        esp += strlen(", expecting ");
        ou = strstr(esp, " or ");
        if (ou != NULL) *ou = '\0';     /* fica com o primeiro esperado */
    }

    printf("ERRO SINTATICO: token inesperado ``%s''",
           yytext[0] ? yytext : "EOF");
    if (esp != NULL) printf(", esperado ``%s''", esp);
    printf(" - LINHA: %d\n", yylineno);
}
