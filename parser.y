%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "codigo.h"

No *raiz = NULL;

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

%type <num> tipo
%type <no> lista_declaracao declaracao declaracao_var declaracao_fun
%type <no> parametros lista_parametros parametro bloco declaracoes_locais
%type <no> lista_comandos comando comando_expressao comando_if comando_while comando_return
%type <no> expressao var expressao_simples soma_expressao termo fator chamada argumentos lista_argumentos
%type <num> comparacao operador_sub_add operador_mul_div

%start programa

%%
/* basicas do programa */

programa : lista_declaracao {raiz = $1; };

lista_declaracao: lista_declaracao declaracao {$$ = adicionarIrmao($1, $2);}
                | declaracao ; 

declaracao: declaracao_var { $$ = $1; }
            |declaracao_fun { $$ = $1; }
            | error T_PV { yyerrok; $$ = NULL; };

declaracao_var: tipo T_ID T_PV { 
                $$ = novoNo(NO_DECL_VAR, yylineno);
                $$->tipo_dado = $1;
                $$->nome= $2;

                }
                | tipo T_ID T_ABRE_COL T_NUM T_FECHA_COL T_PV{
                $$ = novoNo(NO_DECL_VAR, yylineno);
                $$->tipo_dado = $1;
                $$->nome = $2;
                $$->eh_vetor = 1;
                $$->num = $4;
                } 
                | tipo T_ID error T_PV { yyerrok; $$ = NULL } ;

tipo: T_INT  { $$ = TIPO_INT}
    | T_VOID { $$ = TIPO_VOID};

/*=== funcoes=== */

declaracao_fun: tipo T_ID T_ABRE_PAR { $<num>$ = yylineno; /* linha onde a funcao comeca */ } parametros T_FECHA_PAR bloco {
                $$ = novoNo(NO_DECL_FUN, $<num>4);
                $$->tipo_dado = $1;
                $$->nome = $2;
                $$->filho[0] = $5;
                $$->filho[1] = $7;
                };

parametros: lista_parametros { $$ = $1; }
            | T_VOID { $$ = NULL; };

lista_parametros: lista_parametros T_VIRGULA parametro { $$ = adicionarIrmao($1, $3); }
                | parametro { $$ = $1; };

parametro: tipo T_ID {
                $$ = novoNo(NO_PARAM, yylineno);
                $$->tipo_dado = $1;
                $$->nome = $2;
                }
                | tipo T_ID T_ABRE_COL T_FECHA_COL {
                $$ = novoNo(NO_PARAM, yylineno);
                $$->tipo_dado = $1;
                $$->nome = $2;
                $$->eh_vetor = 1;
                };

bloco: T_ABRE_CHAVE declaracoes_locais lista_comandos T_FECHA_CHAVE {
                $$ = novoNo(NO_BLOCO, yylineno);
                $$->filho[0] = $2;
                $$->filho[1] = $3;
                };

declaracoes_locais: declaracoes_locais declaracao_var { $$ = adicionarIrmao($1, $2); }
                | /* vazio */ { $$ = NULL; };

lista_comandos: lista_comandos comando { $$ = adicionarIrmao($1, $2); }
                | /* vazio */ { $$ = NULL; };

/* ===comandos=== */

comando: comando_expressao { $$ = $1; }
                | bloco { $$ = $1; }
                | comando_if { $$ = $1; }
                | comando_while { $$ = $1; }
                | comando_return { $$ = $1; };

comando_expressao: expressao T_PV { $$ = $1; }
                | T_PV { $$ = NULL; }
                | error T_PV { yyerrok; $$ = NULL; };

comando_if: T_IF T_ABRE_PAR expressao T_FECHA_PAR comando %prec SEM_ELSE {
                $$ = novoNo(NO_IF, $3->linha);
                $$->filho[0] = $3;
                $$->filho[1] = $5;
                }
                | T_IF T_ABRE_PAR expressao T_FECHA_PAR comando T_ELSE comando {
                $$ = novoNo(NO_IF, $3->linha);
                $$->filho[0] = $3;
                $$->filho[1] = $5;
                $$->filho[2] = $7;
                };

comando_while: T_WHILE T_ABRE_PAR expressao T_FECHA_PAR comando {
                $$ = novoNo(NO_WHILE, $3->linha);
                $$->filho[0] = $3;
                $$->filho[1] = $5;
                };

comando_return: T_RETURN T_PV { $$ = novoNo(NO_RETURN, yylineno); }
                | T_RETURN expressao T_PV {
                $$ = novoNo(NO_RETURN, $2->linha);
                $$->filho[0] = $2;
                };

/* ===expressoes=== */

expressao: var T_ATRIB expressao {
                $$ = novoNo(NO_ATRIB, $1->linha);
                $$->filho[0] = $1;
                $$->filho[1] = $3;
                }
                | expressao_simples { $$ = $1; };

var: T_ID {
                $$ = novoNo(NO_ID, yylineno);
                $$->nome = $1;
                }
                | T_ID T_ABRE_COL expressao T_FECHA_COL {
                $$ = novoNo(NO_ID, yylineno);
                $$->nome = $1;
                $$->filho[0] = $3; /* indice do vetor */
                };

expressao_simples: soma_expressao comparacao soma_expressao { $$ = novoNoOp($2, $1, $3, $1->linha); }
                | soma_expressao { $$ = $1; };

comparacao: T_MAIOR { $$ = T_MAIOR; }
                | T_MENOR { $$ = T_MENOR; }
                | T_MENOR_IGUAL { $$ = T_MENOR_IGUAL; }
                | T_MAIOR_IGUAL { $$ = T_MAIOR_IGUAL; }
                | T_IGUAL { $$ = T_IGUAL; }
                | T_DIFERENTE { $$ = T_DIFERENTE; };

soma_expressao: soma_expressao operador_sub_add termo { $$ = novoNoOp($2, $1, $3, $1->linha); }
                | termo { $$ = $1; };

operador_sub_add: T_MAIS { $$ = T_MAIS; }
                | T_MENOS { $$ = T_MENOS; };

termo: termo operador_mul_div fator { $$ = novoNoOp($2, $1, $3, $1->linha); }
                | fator { $$ = $1; };

operador_mul_div: T_MULT { $$ = T_MULT; }
                | T_DIV { $$ = T_DIV; };

fator: T_NUM { $$ = novoNoNum($1, yylineno); }
                | var { $$ = $1; }
                | chamada { $$ = $1; }
                | T_ABRE_PAR expressao T_FECHA_PAR { $$ = $2; };

chamada: T_ID T_ABRE_PAR argumentos T_FECHA_PAR {
                $$ = novoNo(NO_CHAMADA, yylineno);
                $$->nome = $1;
                $$->filho[0] = $3; /* lista de argumentos */
                };

argumentos: lista_argumentos { $$ = $1; }
                | /* vazio */ { $$ = NULL; };

lista_argumentos: lista_argumentos T_VIRGULA expressao { $$ = adicionarIrmao($1, $3); }
                | expressao { $$ = $1; };


%%

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 1; }
    }
    int r = yyparse();
    if (r != 0 || yynerrs > 0) return 1;
    printf("\n===== ARVORE SINTATICA =====\n");
    imprimirArvore(raiz, 0);
    printf("\n===== CODIGO INTERMEDIARIO =====\n");
    gerarCodigo(raiz);
    return 0;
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
