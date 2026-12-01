#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codigo.h"
#include "tabela.h"
#include "util.h"

static int total_temp, total_rotulo;

static char *novoTemp(void) {
    char nome[32];
    snprintf(nome, sizeof nome, "t%d", ++total_temp);
    return copiarTexto(nome);
}

static char *novoRotulo(void) {
    char nome[32];
    snprintf(nome, sizeof nome, "L%d", ++total_rotulo);
    return copiarTexto(nome);
}

static char *gerarExpr(const No *no);
static void gerarComando(const No *no);

/* A semantica ja resolveu cada uso para um simbolo da tabela. */
static const char *nomeCodigo(const No *no) {
    return no->simbolo->nome_codigo;
}

static char *gerarChamada(const No *no, int usa_resultado) {
    const No *arg;
    char **lugares, *temp;
    int total = 0, i = 0;

    if (no->simbolo->embutida && strcmp(no->nome, "input") == 0) {
        temp = novoTemp();
        printf("%s = input\n", temp);
        return temp;
    }
    if (no->simbolo->embutida && strcmp(no->nome, "output") == 0) {
        temp = gerarExpr(no->filho[0]);
        printf("output %s\n", temp);
        free(temp);
        return copiarTexto("");
    }
    for (arg = no->filho[0]; arg != NULL; arg = arg->irmao) total++;
    lugares = alocarMemoria((total + 1) * sizeof(char *));
    /* Avalia da esquerda para a direita antes de empilhar os parametros. */
    for (arg = no->filho[0]; arg != NULL; arg = arg->irmao) lugares[i++] = gerarExpr(arg);
    for (i = 0; i < total; i++) {
        printf("param %s\n", lugares[i]);
        free(lugares[i]);
    }
    free(lugares);
    if (usa_resultado) {
        temp = novoTemp();
        printf("%s = call %s, %d\n", temp, nomeCodigo(no), total);
        return temp;
    }
    printf("call %s, %d\n", nomeCodigo(no), total);
    return copiarTexto("");
}

static char *gerarExpr(const No *no) {
    char texto[32];
    char *esq, *dir, *indice, *valor, *temp;
    switch (no->tipo) {
        case NO_NUM:
            snprintf(texto, sizeof texto, "%d", no->num);
            return copiarTexto(texto);
        case NO_ID:
            if (no->filho[0] == NULL && no->simbolo->eh_vetor) {
                return copiarTexto(nomeCodigo(no)); /* vetor passado por referencia */
            }
            temp = novoTemp();
            if (no->filho[0] == NULL) {
                /* Copia o valor antes que outra subexpressao possa muda-lo. */
                printf("%s = %s\n", temp, nomeCodigo(no));
            } else {
                indice = gerarExpr(no->filho[0]);
                printf("%s = %s[%s]\n", temp, nomeCodigo(no), indice);
                free(indice);
            }
            return temp;
        case NO_OP:
            esq = gerarExpr(no->filho[0]);
            dir = gerarExpr(no->filho[1]);
            temp = novoTemp();
            printf("%s = %s %s %s\n", temp, esq, textoOp(no->op), dir);
            free(esq);
            free(dir);
            return temp;
        case NO_ATRIB:
            indice = NULL;
            if (no->filho[0]->filho[0] != NULL) indice = gerarExpr(no->filho[0]->filho[0]);
            valor = gerarExpr(no->filho[1]);
            if (indice == NULL) printf("%s = %s\n", nomeCodigo(no->filho[0]), valor);
            else {
                printf("%s[%s] = %s\n", nomeCodigo(no->filho[0]), indice, valor);
                free(indice);
            }
            return valor; /* a atribuicao tambem tem valor: a = b = 3 */
        case NO_CHAMADA:
            return gerarChamada(no, 1);
        default:
            return copiarTexto("");
    }
}

static void gerarIf(const No *no) {
    char *condicao = gerarExpr(no->filho[0]);
    char *falso = novoRotulo();
    printf("ifFalse %s goto %s\n", condicao, falso);
    free(condicao);
    gerarComando(no->filho[1]);
    if (no->filho[2] == NULL) printf("%s:\n", falso);
    else {
        char *fim = novoRotulo();
        printf("goto %s\n%s:\n", fim, falso);
        gerarComando(no->filho[2]);
        printf("%s:\n", fim);
        free(fim);
    }
    free(falso);
}

static void gerarWhile(const No *no) {
    char *inicio = novoRotulo(), *fim = novoRotulo(), *condicao;
    printf("%s:\n", inicio);
    condicao = gerarExpr(no->filho[0]);
    printf("ifFalse %s goto %s\n", condicao, fim);
    free(condicao);
    gerarComando(no->filho[1]);
    printf("goto %s\n%s:\n", inicio, fim);
    free(inicio);
    free(fim);
}

static void gerarDeclaracao(const No *no, const char *classe) {
    printf("%s %s", classe, nomeCodigo(no));
    if (no->eh_vetor) {
        if (no->tipo == NO_PARAM) printf("[]");
        else printf("[%d]", no->num);
    }
    printf("\n");
}

static void gerarComando(const No *no) {
    const No *item;
    char *valor;
    if (no == NULL) return;
    switch (no->tipo) {
        case NO_BLOCO:
            for (item = no->filho[0]; item != NULL; item = item->irmao) gerarDeclaracao(item, "local");
            for (item = no->filho[1]; item != NULL; item = item->irmao) gerarComando(item);
            break;
        case NO_IF: gerarIf(no); break;
        case NO_WHILE: gerarWhile(no); break;
        case NO_RETURN:
            if (no->filho[0] == NULL) printf("return\n");
            else {
                valor = gerarExpr(no->filho[0]);
                printf("return %s\n", valor);
                free(valor);
            }
            break;
        case NO_CHAMADA:
            valor = gerarChamada(no, 0);
            free(valor);
            break;
        default:
            valor = gerarExpr(no);
            free(valor);
            break;
    }
}

void gerarCodigo(const No *arvore) {
    const No *decl, *param;
    total_temp = total_rotulo = 0;
    printf("entry main\n");
    for (decl = arvore; decl != NULL; decl = decl->irmao) {
        if (decl->tipo == NO_DECL_VAR) gerarDeclaracao(decl, "global");
        else if (decl->tipo == NO_DECL_FUN) {
            printf("func %s:\n", nomeCodigo(decl));
            for (param = decl->filho[0]; param != NULL; param = param->irmao) gerarDeclaracao(param, "receive");
            gerarComando(decl->filho[1]);
            if (decl->tipo_dado == TIPO_VOID) printf("return\n");
            printf("endfunc\n");
        }
    }
}
