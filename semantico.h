#ifndef SEMANTICO_H
#define SEMANTICO_H

#include "ast.h"

/* Preenche a tabela, liga usos as declaracoes e devolve o total de erros. */
int analisarSemantica(No *arvore);

#endif
