#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.tab.h"

No *novoNo( TipoNo tipo, int linha) {
    No *no = calloc(1, sizeof(No)); /* zera todos os campos*/
    if (no == NULL){
        fprintf(stderr, "Erro: sem memoria\n");
        exit(EXIT_FAILURE);

    }
    no->tipo = tipo;
    no->linha = linha;
    return no;
}

No *novoNoNum( int valor, int linha) { /* funcao cria um novo no e atribui o valor*/
    No *no = novoNo(NO_NUM, linha);
    no->num = valor;
    return no;
}

No *novoNoOp(int op, No *esq, No *dir, int linha) { /* cria um novo no e atribui a operacao e as expressoes*/
    No *no = novoNo(NO_OP, linha);
    no->op = op;
    no->filho[0] = esq;
    no->filho[1] = dir;
    return no;
}

/* poe "novo" no fim da lista e devolve o inicio dela */
No *adicionarIrmao(No *lista, No *novo) {
    No *p;
    if (lista == NULL) return novo;
    p = lista;
    while (p->irmao != NULL) p = p->irmao;
    p->irmao = novo;
    return lista;
}

const char *textoOp(int op) {
    switch (op) {
        case T_MAIS:        return "+";
        case T_MENOS:       return "-";
        case T_MULT:        return "*";
        case T_DIV:         return "/";
        case T_MENOR:       return "<";
        case T_MENOR_IGUAL: return "<=";
        case T_MAIOR:       return ">";
        case T_MAIOR_IGUAL: return ">=";
        case T_IGUAL:       return "==";
        case T_DIFERENTE:   return "!=";
        default:            return "?";
    }
}

void liberarArvore(No *no) {
    while (no != NULL) {
        No *seguinte = no->irmao;
        int i;
        for (i = 0; i < 3; i++) liberarArvore(no->filho[i]);
        free(no->nome);
        free(no);
        no = seguinte;
    }
}

static const char *textoTipo(TipoDado t) {
    if (t == TIPO_INT) {
        return "int";
    } else {
        return "void";
    }
}

void imprimirArvore(const No *no, int nivel) {
    int i;
    for (; no != NULL; no = no->irmao) {    /* percorre a lista */
        printf("%*s", nivel * 2, "");       /* recuo */
        switch (no->tipo) {
            case NO_DECL_VAR:
                printf("Variavel: %s %s", textoTipo(no->tipo_dado), no->nome);
                if (no->eh_vetor) printf("[%d]", no->num);
                printf("\n");
                break;
            case NO_DECL_FUN:
                printf("Funcao: %s %s\n", textoTipo(no->tipo_dado), no->nome);
                break;
            case NO_PARAM:
                printf("Parametro: %s %s%s\n", textoTipo(no->tipo_dado),
                       no->nome, no->eh_vetor ? "[]" : "");
                break;
            case NO_BLOCO:   printf("Bloco\n");       break;
            case NO_IF:      printf("If\n");          break;
            case NO_WHILE:   printf("While\n");       break;
            case NO_RETURN:  printf("Return\n");      break;
            case NO_ATRIB:   printf("Atribuicao\n");  break;
            case NO_OP:      printf("Operador: %s\n", textoOp(no->op)); break;
            case NO_ID:      printf("Id: %s\n", no->nome);              break;
            case NO_NUM:     printf("Numero: %d\n", no->num);           break;
            case NO_CHAMADA: printf("Chamada: %s\n", no->nome);         break;
        }
        for (i = 0; i < 3; i++)             /* filhos, um nivel abaixo */
            imprimirArvore(no->filho[i], nivel + 1);
    }
}
