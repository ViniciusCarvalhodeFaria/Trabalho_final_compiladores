#ifndef AST_H

#define AST_H

typedef enum {
    NO_DECL_VAR, NO_DECL_FUN, NO_PARAM,
    NO_BLOCO, NO_IF, NO_WHILE, NO_RETURN,
    NO_ATRIB, NO_OP, NO_ID, NO_NUM, NO_CHAMADA
} TipoNo;

typedef enum { TIPO_VOID, TIPO_INT } TipoDado;

struct Simbolo;

typedef struct No {
    TipoNo tipo;
    TipoDado tipo_dado;     /* declaracoes e parametros */
    int linha;              /* para as mensagens de erro */
    int num;                /* valor do numero ou tamanho do vetor */
    int op;                 /* token do operador: T_MAIS, T_MENOR... */
    int eh_vetor;           /* 1 se a declaracao/parametro for vetor */
    char *nome;             /* variavel ou funcao */
    struct Simbolo *simbolo; /* declaracao resolvida pela analise semantica */
    struct No *filho[3];
    struct No *irmao;       /* proximo item de uma lista */
} No;

No *novoNo(TipoNo tipo, int linha);
No *novoNoNum(int valor, int linha);
No *novoNoOp(int op, No *esq, No *dir, int linha);
No *adicionarIrmao(No *lista, No *novo);
void imprimirArvore(const No *no, int nivel);
void liberarArvore(No *no);
const char *textoOp(int op);

#endif
