%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "codigo.h"
#include "tabela.h"
#include "semantico.h"

No *raiz = NULL;
int yylex(void);
void yyerror(const char *s);
extern FILE *yyin;
extern char *yytext;
%}

%define parse.error verbose
%locations

%union {
    int num;
    char *nome;
    struct No *no;
}

%token<num> T_NUM "numero"
%token<nome> T_ID "identificador"
%token T_INT "int" T_VOID "void" T_IF "if" T_ELSE "else" T_WHILE "while" T_RETURN "return"
%token T_MAIS "+" T_MENOS "-" T_MULT "*" T_DIV "/"
%token T_MENOR "<" T_MENOR_IGUAL "<=" T_MAIOR ">" T_MAIOR_IGUAL ">="
%token T_IGUAL "==" T_DIFERENTE "!=" T_ATRIB "="
%token T_PV ";" T_VIRGULA ","
%token T_ABRE_PAR "(" T_FECHA_PAR ")"
%token T_ABRE_COL "[" T_FECHA_COL "]"
%token T_ABRE_CHAVE "{" T_FECHA_CHAVE "}"

%precedence SEM_ELSE
%precedence T_ELSE

%type <num> tipo comparacao operador_sub_add operador_mul_div
%type <no> lista_declaracao declaracao declaracao_var declaracao_fun
%type <no> parametros lista_parametros parametro bloco declaracoes_locais
%type <no> lista_comandos comando comando_expressao comando_if comando_while comando_return
%type <no> expressao var expressao_simples soma_expressao termo fator chamada argumentos lista_argumentos

/* Memoria de valores descartados durante a recuperacao de erros. */
%destructor { free($$); } <nome>
%destructor { liberarArvore($$); } <no>

%start programa

%%

programa: lista_declaracao { raiz = $1; };

lista_declaracao:
      lista_declaracao declaracao { $$ = adicionarIrmao($1, $2); }
    | declaracao { $$ = $1; };

declaracao:
      declaracao_var { $$ = $1; }
    | declaracao_fun { $$ = $1; }
    | error T_PV { yyerrok; $$ = NULL; };

declaracao_var:
      tipo T_ID T_PV {
          $$ = novoNo(NO_DECL_VAR, @2.first_line);
          $$->tipo_dado = $1; $$->nome = $2;
      }
    | tipo T_ID T_ABRE_COL T_NUM T_FECHA_COL T_PV {
          $$ = novoNo(NO_DECL_VAR, @2.first_line);
          $$->tipo_dado = $1; $$->nome = $2;
          $$->eh_vetor = 1; $$->num = $4;
      }
    | tipo T_ID error T_PV { free($2); yyerrok; $$ = NULL; };

tipo: T_INT { $$ = TIPO_INT; } | T_VOID { $$ = TIPO_VOID; };

declaracao_fun:
    tipo T_ID T_ABRE_PAR parametros T_FECHA_PAR bloco {
        $$ = novoNo(NO_DECL_FUN, @2.first_line);
        $$->tipo_dado = $1; $$->nome = $2;
        $$->filho[0] = $4; $$->filho[1] = $6;
    };

parametros: lista_parametros { $$ = $1; } | T_VOID { $$ = NULL; };
lista_parametros:
      lista_parametros T_VIRGULA parametro { $$ = adicionarIrmao($1, $3); }
    | parametro { $$ = $1; };
parametro:
      tipo T_ID {
          $$ = novoNo(NO_PARAM, @2.first_line);
          $$->tipo_dado = $1; $$->nome = $2;
      }
    | tipo T_ID T_ABRE_COL T_FECHA_COL {
          $$ = novoNo(NO_PARAM, @2.first_line);
          $$->tipo_dado = $1; $$->nome = $2; $$->eh_vetor = 1;
      };

bloco:
    T_ABRE_CHAVE declaracoes_locais lista_comandos T_FECHA_CHAVE {
        $$ = novoNo(NO_BLOCO, @1.first_line);
        $$->filho[0] = $2; $$->filho[1] = $3;
    };
declaracoes_locais:
      declaracoes_locais declaracao_var { $$ = adicionarIrmao($1, $2); }
    | %empty { $$ = NULL; };
lista_comandos:
      lista_comandos comando { $$ = adicionarIrmao($1, $2); }
    | %empty { $$ = NULL; };

comando:
      comando_expressao { $$ = $1; }
    | bloco { $$ = $1; }
    | comando_if { $$ = $1; }
    | comando_while { $$ = $1; }
    | comando_return { $$ = $1; };
comando_expressao:
      expressao T_PV { $$ = $1; }
    | T_PV { $$ = NULL; }
    | error T_PV { yyerrok; $$ = NULL; };
comando_if:
      T_IF T_ABRE_PAR expressao T_FECHA_PAR comando %prec SEM_ELSE {
          $$ = novoNo(NO_IF, @1.first_line);
          $$->filho[0] = $3; $$->filho[1] = $5;
      }
    | T_IF T_ABRE_PAR expressao T_FECHA_PAR comando T_ELSE comando {
          $$ = novoNo(NO_IF, @1.first_line);
          $$->filho[0] = $3; $$->filho[1] = $5; $$->filho[2] = $7;
      };
comando_while:
    T_WHILE T_ABRE_PAR expressao T_FECHA_PAR comando {
        $$ = novoNo(NO_WHILE, @1.first_line);
        $$->filho[0] = $3; $$->filho[1] = $5;
    };
comando_return:
      T_RETURN T_PV { $$ = novoNo(NO_RETURN, @1.first_line); }
    | T_RETURN expressao T_PV {
          $$ = novoNo(NO_RETURN, @1.first_line); $$->filho[0] = $2;
      };

expressao:
      var T_ATRIB expressao {
          $$ = novoNo(NO_ATRIB, @2.first_line);
          $$->filho[0] = $1; $$->filho[1] = $3;
      }
    | expressao_simples { $$ = $1; };
var:
      T_ID { $$ = novoNo(NO_ID, @1.first_line); $$->nome = $1; }
    | T_ID T_ABRE_COL expressao T_FECHA_COL {
          $$ = novoNo(NO_ID, @1.first_line);
          $$->nome = $1; $$->filho[0] = $3;
      };
expressao_simples:
      soma_expressao comparacao soma_expressao { $$ = novoNoOp($2, $1, $3, @2.first_line); }
    | soma_expressao { $$ = $1; };
comparacao:
      T_MAIOR { $$ = T_MAIOR; } | T_MENOR { $$ = T_MENOR; }
    | T_MENOR_IGUAL { $$ = T_MENOR_IGUAL; } | T_MAIOR_IGUAL { $$ = T_MAIOR_IGUAL; }
    | T_IGUAL { $$ = T_IGUAL; } | T_DIFERENTE { $$ = T_DIFERENTE; };
soma_expressao:
      soma_expressao operador_sub_add termo { $$ = novoNoOp($2, $1, $3, @2.first_line); }
    | termo { $$ = $1; };
operador_sub_add: T_MAIS { $$ = T_MAIS; } | T_MENOS { $$ = T_MENOS; };
termo:
      termo operador_mul_div fator { $$ = novoNoOp($2, $1, $3, @2.first_line); }
    | fator { $$ = $1; };
operador_mul_div: T_MULT { $$ = T_MULT; } | T_DIV { $$ = T_DIV; };
fator:
      T_NUM { $$ = novoNoNum($1, @1.first_line); }
    | var { $$ = $1; }
    | chamada { $$ = $1; }
    | T_ABRE_PAR expressao T_FECHA_PAR { $$ = $2; };
chamada:
    T_ID T_ABRE_PAR argumentos T_FECHA_PAR {
        $$ = novoNo(NO_CHAMADA, @1.first_line);
        $$->nome = $1; $$->filho[0] = $3;
    };
argumentos: lista_argumentos { $$ = $1; } | %empty { $$ = NULL; };
lista_argumentos:
      lista_argumentos T_VIRGULA expressao { $$ = adicionarIrmao($1, $3); }
    | expressao { $$ = $1; };

%%

int main(int argc, char **argv) {
    int resultado;
    if (argc > 2) {
        fprintf(stderr, "Uso: %s [arquivo.cm]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2) {
        yyin = fopen(argv[1], "r");
        if (yyin == NULL) { perror(argv[1]); return EXIT_FAILURE; }
    }
    resultado = yyparse();
    if (argc == 2) fclose(yyin);
    if (resultado != 0 || yynerrs > 0) {
        liberarArvore(raiz);
        return EXIT_FAILURE;
    }
    resultado = analisarSemantica(raiz);
    if (resultado == 0) {
        printf("===== TABELA DE SIMBOLOS =====\n");
        imprimirTabela();
        printf("\n===== ARVORE SINTATICA =====\n");
        imprimirArvore(raiz, 0);
        printf("\n===== CODIGO INTERMEDIARIO =====\n");
        gerarCodigo(raiz);
    }
    liberarTabela();
    liberarArvore(raiz);
    return resultado == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

void yyerror(const char *s) {
    char msg[512], *esperado, *ou;
    strncpy(msg, s, sizeof msg - 1);
    msg[sizeof msg - 1] = '\0';
    esperado = strstr(msg, ", expecting ");
    if (esperado != NULL) {
        esperado += strlen(", expecting ");
        ou = strstr(esperado, " or ");
        if (ou != NULL) *ou = '\0';
    }
    fprintf(stderr, "ERRO SINTATICO: token inesperado ``%s'', esperado ``%s'' - LINHA: %d\n",
            yytext[0] ? yytext : "EOF",
            esperado == NULL ? "token valido" : esperado, yylloc.first_line);
}
