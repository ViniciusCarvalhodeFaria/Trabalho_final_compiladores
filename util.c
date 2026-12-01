#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

void *alocarMemoria(size_t tamanho) {
    void *memoria = calloc(1, tamanho);
    if (memoria == NULL) {
        fprintf(stderr, "Erro: sem memoria\n");
        exit(EXIT_FAILURE);
    }
    return memoria;
}

/* Versao em C padrao: nao depende de strdup. */
char *copiarTexto(const char *texto) {
    char *copia = alocarMemoria(strlen(texto) + 1);
    strcpy(copia, texto);
    return copia;
}
