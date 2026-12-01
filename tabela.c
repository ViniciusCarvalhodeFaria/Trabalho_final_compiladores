#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabela.h"
#include "util.h"

static int proximo_id = 0;
static Escopo *escopos = NULL, *ultimo_escopo = NULL;
static Simbolo *simbolos = NULL, *ultimo_simbolo = NULL;

Escopo *criarEscopo(Escopo *pai) {
    Escopo *novo = alocarMemoria(sizeof(Escopo));
    novo->id = proximo_id++;
    novo->pai = pai;
    novo->nome = copiarTexto(pai == NULL ? "global" : "bloco");
    if (ultimo_escopo != NULL) ultimo_escopo->proximo = novo;
    else escopos = novo;
    ultimo_escopo = novo;
    return novo;
}

void nomearEscopo(Escopo *escopo, const char *nome) {
    free(escopo->nome);
    escopo->nome = copiarTexto(nome);
}

/* Apenas o mesmo escopo: detecta declaracoes duplicadas. */
Simbolo *buscarNoEscopo(const char *nome, const Escopo *escopo) {
    Simbolo *s;
    for (s = simbolos; s != NULL; s = s->proximo) {
        if (s->escopo == escopo && strcmp(s->nome, nome) == 0) return s;
    }
    return NULL;
}

/* Procura no bloco atual, depois nos escopos externos. */
Simbolo *buscarSimbolo(const char *nome, const Escopo *escopo) {
    for (; escopo != NULL; escopo = escopo->pai) {
        Simbolo *s = buscarNoEscopo(nome, escopo);
        if (s != NULL) return s;
    }
    return NULL;
}

Simbolo *primeiroSimbolo(void) {
    return simbolos;
}

Simbolo *inserirSimbolo(const char *nome, TipoDado tipo,
                       CategoriaSimbolo categoria, Escopo *escopo,
                       No *declaracao) {
    Simbolo *s;
    size_t tamanho;
    if (buscarNoEscopo(nome, escopo) != NULL) return NULL;
    s = alocarMemoria(sizeof(Simbolo));
    s->usada = 0;
    s->nome = copiarTexto(nome);
    s->tipo = tipo;
    s->categoria = categoria;
    s->escopo = escopo;
    s->declaracao = declaracao;
    if (declaracao != NULL) {
        s->linha = declaracao->linha;
        s->eh_vetor = declaracao->eh_vetor;
        s->tamanho = declaracao->num;
        declaracao->simbolo = s;
    }
    tamanho = strlen(nome) + 40;
    s->nome_codigo = alocarMemoria(tamanho);
    if (categoria == SIM_FUNCAO) snprintf(s->nome_codigo, tamanho, "%s", nome);
    else snprintf(s->nome_codigo, tamanho, "%s@s%d", nome, escopo->id);
    if (ultimo_simbolo != NULL) ultimo_simbolo->proximo = s;
    else simbolos = s;
    ultimo_simbolo = s;
    return s;
}

void imprimirTabela(void) {
    Simbolo *s;
    printf("NOME | TIPO | CATEGORIA | ESCOPO | PAI | LINHA | DETALHES\n");
    for (s = simbolos; s != NULL; s = s->proximo) {
        const char *categoria = s->categoria == SIM_FUNCAO ? "funcao" :
                                s->categoria == SIM_PARAMETRO ? "parametro" : "variavel";
        printf("%s | %s | %s | %s#%d | %d | %d", s->nome,
               s->tipo == TIPO_INT ? "int" : "void", categoria,
               s->escopo->nome, s->escopo->id,
               s->escopo->pai == NULL ? -1 : s->escopo->pai->id, s->linha);
        if (s->embutida) printf(" | embutida");
        else if (s->eh_vetor && s->categoria == SIM_PARAMETRO) printf(" | vetor[]");
        else if (s->eh_vetor) printf(" | vetor[%d]", s->tamanho);
        else if (s->categoria != SIM_FUNCAO) printf(" | %s", s->nome_codigo);
        if (s->categoria == SIM_FUNCAO) {
            const No *p = s->declaracao == NULL ? NULL : s->declaracao->filho[0];
            int primeiro = 1;
            printf(" | parametros: (");
            if (s->embutida && strcmp(s->nome, "output") == 0) printf("int");
            for (; p != NULL; p = p->irmao) {
                printf("%s%s%s", primeiro ? "" : ", ",
                       p->tipo_dado == TIPO_INT ? "int" : "void", p->eh_vetor ? "[]" : "");
                primeiro = 0;
            }
            printf(")");
        }
        printf("\n");
    }
}

void liberarTabela(void) {
    while (simbolos != NULL) {
        Simbolo *seguinte = simbolos->proximo;
        free(simbolos->nome);
        free(simbolos->nome_codigo);
        free(simbolos);
        simbolos = seguinte;
    }
    while (escopos != NULL) {
        Escopo *seguinte = escopos->proximo;
        free(escopos->nome);
        free(escopos);
        escopos = seguinte;
    }
    ultimo_simbolo = NULL;
    ultimo_escopo = NULL;
    proximo_id = 0;
}
