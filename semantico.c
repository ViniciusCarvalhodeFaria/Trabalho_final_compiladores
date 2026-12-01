#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "semantico.h"
#include "tabela.h"
#include "parser.tab.h"

typedef enum { EXPR_ERRO, EXPR_INT, EXPR_VOID, EXPR_VETOR } TipoExpressao;
static int erros;

static void erro(const char *nome, int linha, const char *motivo) {
    fprintf(stderr, "ERRO SEMANTICO: identificador ``%s'' - LINHA: %d\n", nome, linha);
    fprintf(stderr, "  motivo: %s\n", motivo);
    erros++;
}

static const char *nomeExpressao(const No *no) {
    if (no->nome != NULL) return no->nome;
    if (no->tipo == NO_ATRIB) return nomeExpressao(no->filho[0]);
    if (no->tipo == NO_OP) return textoOp(no->op);
    return "expressao";
}

static TipoExpressao analisarExpr(No *no, Escopo *escopo);

static TipoExpressao analisarChamada(No *no, Escopo *escopo) {
    Simbolo *s = buscarSimbolo(no->nome, escopo);
    No *arg, *param = NULL;
    int total = 0, esperado = 0, antes = erros;
    no->simbolo = s;
    if (s == NULL) erro(no->nome, no->linha, "funcao nao declarada antes do uso");
    else if (s->categoria != SIM_FUNCAO) erro(no->nome, no->linha, "identificador nao e uma funcao");
    else if (s->embutida) esperado = strcmp(s->nome, "output") == 0 ? 1 : 0;
    else {
        param = s->declaracao->filho[0];
        for (arg = param; arg != NULL; arg = arg->irmao) esperado++;
    }
    for (arg = no->filho[0]; arg != NULL; arg = arg->irmao) {
        TipoExpressao recebido = analisarExpr(arg, escopo);
        if (s != NULL && s->categoria == SIM_FUNCAO && total < esperado) {
            TipoExpressao exigido = param != NULL && param->eh_vetor ? EXPR_VETOR : EXPR_INT;
            if (recebido != EXPR_ERRO && recebido != exigido) {
                erro(no->nome, arg->linha, "tipo do argumento incompativel com o parametro");
            }
        }
        if (param != NULL) param = param->irmao;
        total++;
    }
    if (s != NULL && s->categoria == SIM_FUNCAO && total != esperado) {
        erro(no->nome, no->linha, "quantidade incorreta de argumentos");
    }
    if (erros != antes) return EXPR_ERRO;
    return s->tipo == TIPO_INT ? EXPR_INT : EXPR_VOID;
}

static TipoExpressao analisarExpr(No *no, Escopo *escopo) {
    TipoExpressao esq, dir;
    Simbolo *s;
    switch (no->tipo) {
        case NO_NUM: return EXPR_INT;
        case NO_ID:
            s = buscarSimbolo(no->nome, escopo);
            no->simbolo = s;
            if (no->filho[0] != NULL) {
                esq = analisarExpr(no->filho[0], escopo);
                if (esq != EXPR_ERRO && esq != EXPR_INT) {
                    erro(no->nome, no->linha, "indice de vetor deve ser inteiro");
                }
            }
            if (s == NULL) {
                erro(no->nome, no->linha, "identificador nao declarado antes do uso");
                return EXPR_ERRO;
            }
            if (s->categoria == SIM_FUNCAO) {
                erro(no->nome, no->linha, "funcao deve ser usada em uma chamada");
                return EXPR_ERRO;
            }
            if (no->filho[0] != NULL && !s->eh_vetor) {
                erro(no->nome, no->linha, "variavel simples usada como vetor");
                return EXPR_ERRO;
            }
            if (s->tipo == TIPO_VOID) return EXPR_ERRO;
            /* Leitura, escrita e passagem de vetor contam como referencia. */
            s->usada = 1;
            return s->eh_vetor && no->filho[0] == NULL ? EXPR_VETOR : EXPR_INT;
        case NO_CHAMADA: return analisarChamada(no, escopo);
        case NO_OP:
            esq = analisarExpr(no->filho[0], escopo);
            dir = analisarExpr(no->filho[1], escopo);
            if (esq == EXPR_ERRO || dir == EXPR_ERRO) return EXPR_ERRO;
            if (esq != EXPR_INT || dir != EXPR_INT) {
                erro(textoOp(no->op), no->linha, "operacao exige dois valores inteiros");
                return EXPR_ERRO;
            }
            return EXPR_INT;
        case NO_ATRIB:
            esq = analisarExpr(no->filho[0], escopo);
            dir = analisarExpr(no->filho[1], escopo);
            if (esq == EXPR_ERRO || dir == EXPR_ERRO) return EXPR_ERRO;
            if (esq != EXPR_INT || dir != EXPR_INT) {
                erro(nomeExpressao(no), no->linha, "atribuicao exige variavel inteira e valor inteiro");
                return EXPR_ERRO;
            }
            return EXPR_INT;
        default: return EXPR_ERRO;
    }
}

static void declararVariavel(No *no, Escopo *escopo, CategoriaSimbolo categoria) {
    if (no->tipo_dado != TIPO_INT) {
        erro(no->nome, no->linha, "variaveis e parametros devem ter tipo int");
    }
    if (categoria == SIM_VARIAVEL && no->eh_vetor && no->num <= 0) {
        erro(no->nome, no->linha, "vetor deve ter tamanho positivo");
    }
    if (inserirSimbolo(no->nome, no->tipo_dado, categoria, escopo, no) == NULL) {
        erro(no->nome, no->linha, "declaracao duplicada no mesmo escopo");
    }
}

static void analisarComando(No *no, Escopo *escopo, const No *funcao);

static void analisarBloco(No *bloco, Escopo *escopo, const No *funcao) {
    No *no;
    for (no = bloco->filho[0]; no != NULL; no = no->irmao) declararVariavel(no, escopo, SIM_VARIAVEL);
    for (no = bloco->filho[1]; no != NULL; no = no->irmao) analisarComando(no, escopo, funcao);
}

static void analisarComando(No *no, Escopo *escopo, const No *funcao) {
    TipoExpressao tipo;
    if (no == NULL) return;
    switch (no->tipo) {
        case NO_BLOCO: {
            Escopo *interno = criarEscopo(escopo);
            char nome[40];
            snprintf(nome, sizeof nome, "bloco-linha-%d", no->linha);
            nomearEscopo(interno, nome);
            analisarBloco(no, interno, funcao);
            break;
        }
        case NO_IF:
        case NO_WHILE:
            tipo = analisarExpr(no->filho[0], escopo);
            if (tipo != EXPR_ERRO && tipo != EXPR_INT) {
                erro(nomeExpressao(no->filho[0]), no->linha, "condicao deve ser inteira");
            }
            analisarComando(no->filho[1], escopo, funcao);
            if (no->tipo == NO_IF) analisarComando(no->filho[2], escopo, funcao);
            break;
        case NO_RETURN:
            if (no->filho[0] == NULL) {
                if (funcao->tipo_dado == TIPO_INT) erro(funcao->nome, no->linha, "funcao int deve retornar um inteiro");
            } else {
                tipo = analisarExpr(no->filho[0], escopo);
                if (funcao->tipo_dado == TIPO_VOID) erro(funcao->nome, no->linha, "funcao void nao pode retornar valor");
                else if (tipo != EXPR_ERRO && tipo != EXPR_INT) erro(funcao->nome, no->linha, "retorno deve ser inteiro");
            }
            break;
        default:
            tipo = analisarExpr(no, escopo);
            if (tipo == EXPR_VETOR) erro(nomeExpressao(no), no->linha, "vetor sem indice so pode ser argumento de parametro vetor");
            break;
    }
}

/* Apenas para analisar o fluxo; o gerador continua emitindo sem otimizar. */
static int constante(const No *no, int *valor) {
    int a, b;
    long long resultado;
    if (no->tipo == NO_NUM) { *valor = no->num; return 1; }
    if (no->tipo != NO_OP || !constante(no->filho[0], &a) || !constante(no->filho[1], &b)) return 0;
    switch (no->op) {
        case T_MAIS: resultado = (long long)a + b; break;
        case T_MENOS: resultado = (long long)a - b; break;
        case T_MULT: resultado = (long long)a * b; break;
        case T_DIV:
            if (b == 0) return 0;
            resultado = (long long)a / b;
            break;
        case T_MENOR: resultado = a < b; break;
        case T_MENOR_IGUAL: resultado = a <= b; break;
        case T_MAIOR: resultado = a > b; break;
        case T_MAIOR_IGUAL: resultado = a >= b; break;
        case T_IGUAL: resultado = a == b; break;
        case T_DIFERENTE: resultado = a != b; break;
        default: return 0;
    }
    if (resultado < INT_MIN || resultado > INT_MAX) return 0;
    *valor = (int)resultado;
    return 1;
}

/* Pode chegar ao comando seguinte? C- nao tem break nem continue. */
static int podeTerminar(const No *no) {
    const No *item;
    int valor;
    if (no == NULL) return 1;
    if (no->tipo == NO_RETURN) return 0;
    if (no->tipo == NO_IF) {
        if (constante(no->filho[0], &valor)) return podeTerminar(no->filho[valor ? 1 : 2]);
        return podeTerminar(no->filho[1]) || podeTerminar(no->filho[2]);
    }
    if (no->tipo == NO_WHILE) {
        return !constante(no->filho[0], &valor) || valor == 0;
    }
    if (no->tipo == NO_BLOCO) {
        for (item = no->filho[1]; item != NULL; item = item->irmao) if (!podeTerminar(item)) return 0;
    }
    return 1;
}

int analisarSemantica(No *arvore) {
    Escopo *global;
    Simbolo *s, *principal;
    No *no, *ultimo = NULL;
    liberarTabela();
    erros = 0;
    global = criarEscopo(NULL);
    s = inserirSimbolo("input", TIPO_INT, SIM_FUNCAO, global, NULL);
    s->embutida = 1;
    s = inserirSimbolo("output", TIPO_VOID, SIM_FUNCAO, global, NULL);
    s->embutida = 1;

    /* Declaracao antes do uso; a propria funcao ja esta visivel em seu corpo. */
    for (no = arvore; no != NULL; no = no->irmao) {
        ultimo = no;
        if (no->tipo == NO_DECL_VAR) declararVariavel(no, global, SIM_VARIAVEL);
        else if (no->tipo == NO_DECL_FUN) {
            No *p;
            Escopo *escopo = criarEscopo(global);
            nomearEscopo(escopo, no->nome);
            if (inserirSimbolo(no->nome, no->tipo_dado, SIM_FUNCAO, global, no) == NULL) {
                erro(no->nome, no->linha, "declaracao duplicada no mesmo escopo");
            }
            /* Parametros e declaracoes do corpo externo compartilham o escopo. */
            for (p = no->filho[0]; p != NULL; p = p->irmao) declararVariavel(p, escopo, SIM_PARAMETRO);
            analisarBloco(no->filho[1], escopo, no);
            if (no->tipo_dado == TIPO_INT && podeTerminar(no->filho[1])) {
                erro(no->nome, no->linha, "funcao int pode terminar sem retornar um valor");
            }
        }
    }
    principal = buscarNoEscopo("main", global);
    if (principal == NULL || principal->categoria != SIM_FUNCAO) {
        erro("main", ultimo == NULL ? 1 : ultimo->linha, "programa deve declarar void main(void)");
    } else {
        if (principal->tipo != TIPO_VOID || principal->declaracao->filho[0] != NULL) {
            erro("main", principal->linha, "assinatura exigida: void main(void)");
        }
        if (ultimo != principal->declaracao) erro("main", principal->linha, "main deve ser a ultima declaracao do programa");
    }
    /* Globais podem ser usadas em funcoes posteriores: verificar so ao final. */
    if (erros == 0) {
        for (s = primeiroSimbolo(); s != NULL; s = s->proximo) {
            if (s->categoria == SIM_VARIAVEL && !s->usada) {
                erro(s->nome, s->linha, "variavel declarada e nao utilizada");
            }
        }
    }
    return erros;
}
