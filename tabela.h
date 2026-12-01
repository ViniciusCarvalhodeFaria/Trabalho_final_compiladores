#ifndef TABELA_H
#define TABELA_H

#include "ast.h"

typedef enum {
    SIM_VARIAVEL,
    SIM_PARAMETRO,
    SIM_FUNCAO
} CategoriaSimbolo;

typedef struct Escopo {
    int id;
    struct Escopo *pai;
    char *nome;
    struct Escopo *proximo; /* lista para imprimir e liberar os escopos */
} Escopo;

typedef struct Simbolo {
    char *nome;
    TipoDado tipo;
    CategoriaSimbolo categoria;

    int eh_vetor;
    int tamanho;
    int linha;
    int usada;         /* referencia encontrada fora da declaracao */

    Escopo *escopo;
    No *declaracao;
    char *nome_codigo; /* distingue variaveis de escopos diferentes */
    int embutida;      /* input ou output */

    struct Simbolo *proximo;
} Simbolo;

Escopo *criarEscopo(Escopo *pai);
void nomearEscopo(Escopo *escopo, const char *nome);
Simbolo *buscarNoEscopo(const char *nome, const Escopo *escopo);
Simbolo *buscarSimbolo(const char *nome, const Escopo *escopo);
Simbolo *primeiroSimbolo(void);
Simbolo *inserirSimbolo(const char *nome, TipoDado tipo,
                       CategoriaSimbolo categoria, Escopo *escopo,
                       No *declaracao);
void imprimirTabela(void);
void liberarTabela(void);

#endif
