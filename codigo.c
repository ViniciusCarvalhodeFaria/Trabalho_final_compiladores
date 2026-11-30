#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codigo.h"

static int total_temp = 0;     /* quantos temporarios ja foram criados */

/* devolve "t1", "t2", "t3"... */
static char *novoTemp(void) {
    char nome[16];
    total_temp++;
    sprintf(nome, "t%d", total_temp);
    return strdup(nome);
}

static int total_rotulo = 0;   /* quantos rotulos ja foram criados */

/* devolve "L1", "L2", "L3"... */
static char *novoRotulo(void) {
    char nome[16];
    total_rotulo++;
    sprintf(nome, "L%d", total_rotulo);
    return strdup(nome);
}

static char *gerarExpr(const No *no);     /* a chamada usa antes da definicao */

/* usa_resultado: 1 se o valor devolvido pela funcao for aproveitado */
static char *gerarChamada(const No *no, int usa_resultado) {
    const No *arg;
    char **lugares;
    char *temp;
    int total = 0, i = 0;

    if (strcmp(no->nome, "input") == 0) {
        temp = novoTemp();
        printf("%s = input\n", temp);
        return temp;
    }

    if (strcmp(no->nome, "output") == 0 && no->filho[0] != NULL) {
        printf("output %s\n", gerarExpr(no->filho[0]));
        return strdup("");
    }

    for (arg = no->filho[0]; arg != NULL; arg = arg->irmao) {
        total++;
    }

    /* primeiro calcula todos os argumentos, para os "param" sairem juntos */
    lugares = malloc((total + 1) * sizeof(char *));
    for (arg = no->filho[0]; arg != NULL; arg = arg->irmao) {
        lugares[i++] = gerarExpr(arg);
    }
    for (i = 0; i < total; i++) {
        printf("param %s\n", lugares[i]);
    }
    free(lugares);

    if (usa_resultado) {
        temp = novoTemp();
        printf("%s = call %s, %d\n", temp, no->nome, total);
        return temp;
    }
    printf("call %s, %d\n", no->nome, total);
    return strdup("");
}

/* gera o codigo de uma expressao e devolve onde ficou o resultado */
static char *gerarExpr(const No *no) {
    char texto[16];
    char *esq, *dir, *indice, *valor, *temp;

    switch (no->tipo) {
        case NO_NUM:
            sprintf(texto, "%d", no->num);
            return strdup(texto);

        case NO_ID:
            if (no->filho[0] == NULL) {         /* variavel simples */
                return strdup(no->nome);
            }
            indice = gerarExpr(no->filho[0]);   /* posicao de um vetor */
            temp = novoTemp();
            printf("%s = %s[%s]\n", temp, no->nome, indice);
            return temp;

        case NO_OP:
            esq = gerarExpr(no->filho[0]);
            dir = gerarExpr(no->filho[1]);
            temp = novoTemp();
            printf("%s = %s %s %s\n", temp, esq, textoOp(no->op), dir);
            return temp;

        case NO_ATRIB:
            if (no->filho[0]->filho[0] == NULL) {       /* x = valor */
                valor = gerarExpr(no->filho[1]);
                printf("%s = %s\n", no->filho[0]->nome, valor);
            } else {                                    /* v[i] = valor */
                indice = gerarExpr(no->filho[0]->filho[0]);
                valor = gerarExpr(no->filho[1]);
                printf("%s[%s] = %s\n", no->filho[0]->nome, indice, valor);
            }
            return valor;

        case NO_CHAMADA:
            return gerarChamada(no, 1);

        default:                /* os outros nos nao sao expressoes */
            return strdup("");
    }
}

static void gerarComando(const No *no);   /* if e while usam antes da definicao */

static void gerarIf(const No *no) {
    char *condicao, *falso, *fim;

    condicao = gerarExpr(no->filho[0]);
    falso = novoRotulo();
    printf("ifFalse %s goto %s\n", condicao, falso);
    gerarComando(no->filho[1]);                 /* entao */

    if (no->filho[2] == NULL) {                 /* sem else */
        printf("%s:\n", falso);
    } else {
        fim = novoRotulo();
        printf("goto %s\n", fim);               /* pula o else */
        printf("%s:\n", falso);
        gerarComando(no->filho[2]);             /* senao */
        printf("%s:\n", fim);
    }
}

static void gerarWhile(const No *no) {
    char *condicao, *inicio, *fim;

    inicio = novoRotulo();
    fim = novoRotulo();
    printf("%s:\n", inicio);                    /* antes da condicao */
    condicao = gerarExpr(no->filho[0]);
    printf("ifFalse %s goto %s\n", condicao, fim);
    gerarComando(no->filho[1]);                 /* corpo */
    printf("goto %s\n", inicio);                /* testa de novo */
    printf("%s:\n", fim);
}

/* gera o codigo de um comando */
static void gerarComando(const No *no) {
    const No *item;

    if (no == NULL) return;                     /* comando vazio: ; */

    switch (no->tipo) {
        case NO_BLOCO:
            for (item = no->filho[1]; item != NULL; item = item->irmao) {
                gerarComando(item);
            }
            break;

        case NO_IF:
            gerarIf(no);
            break;

        case NO_WHILE:
            gerarWhile(no);
            break;

        case NO_RETURN:
            if (no->filho[0] == NULL) {
                printf("return\n");
            } else {
                printf("return %s\n", gerarExpr(no->filho[0]));
            }
            break;

        case NO_CHAMADA:        /* chamada sozinha: nao guarda o resultado */
            gerarChamada(no, 0);
            break;

        default:                /* atribuicao ou outra expressao */
            gerarExpr(no);
            break;
    }
}

void gerarCodigo(const No *arvore) {
    const No *decl;

    for (decl = arvore; decl != NULL; decl = decl->irmao) {
        if (decl->tipo == NO_DECL_FUN) {
            printf("func %s:\n", decl->nome);
            gerarComando(decl->filho[1]);       /* corpo da funcao */
            printf("endfunc\n");
        }
    }
}
