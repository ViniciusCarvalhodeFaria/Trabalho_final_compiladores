# Compilador C-

Projeto em C para a linguagem C- do Apendice A de Kenneth C. Louden.
O compilador recebe um programa, verifica sua estrutura e suas regras semanticas
e imprime tabela de simbolos, AST e codigo intermediario de tres enderecos.

## Compilar e executar

Requisitos: GCC com suporte a C11, Flex 2.6, Bison 3.8 e GNU Make.
No Windows, WinFlexBison fornece os comandos `win_flex` e `win_bison`.
Os executaveis precisam estar no PATH.

Na pasta do projeto, no PowerShell:

```powershell
mingw32-make
.\compilador.exe caminho/do/seu/programa.cm
```

O Makefile chama Bison, Flex e GCC diretamente. `mingw32-make clean` remove
somente os arquivos gerados; a proxima compilacao recria esses arquivos.
No Windows sao usados `win_bison` e `win_flex`; no Linux, `bison` e `flex`.
As ferramentas e flags podem ser alteradas na chamada, por exemplo:
`mingw32-make CC=gcc BISON=bison FLEX=flex`.

No Linux:

```sh
make
./compilador.exe caminho/do/seu/programa.cm
```

O nome `compilador.exe` e mantido em ambos os sistemas. Essa ferramenta gera IR;
a extensao nao significa que o programa C- de entrada sera transformado em um .exe.

Compilacao manual no Windows:

```powershell
win_bison -Wall -Werror -d parser.y
win_flex -o scanner.c lexer.l
gcc -std=c11 -Wall -Wextra -Werror parser.tab.c scanner.c ast.c codigo.c tabela.c semantico.c util.c -o compilador.exe
```

Sem argumento, o compilador le a entrada padrao. Saidas normais vao para stdout;
diagnosticos vao para stderr. Retorno 0 indica sucesso e retorno 1 indica falha.
O scanner para no primeiro erro lexico. O parser tenta recuperar em `;` para
encontrar outros erros. O semantico acumula erros independentes.
Uma compilacao com erro nao produz codigo intermediario.

## Estrutura do repositorio

| Arquivo | Conteudo |
|---|---|
| `lexer.l` | Scanner (Flex) |
| `parser.y` | Gramatica, construcao da AST e `main()` (Bison) |
| `ast.h`, `ast.c` | Nos da AST, listas, impressao e liberacao |
| `tabela.h`, `tabela.c` | Tabela de simbolos e escopos |
| `semantico.h`, `semantico.c` | Analise semantica |
| `codigo.h`, `codigo.c` | Gerador de codigo de tres enderecos |
| `util.h`, `util.c` | Alocacao verificada e copia de textos |
| `glc.txt` | Gramatica livre de contexto da linguagem |
| `nomes_tokens.txt` | Nomes dos tokens |
| `Makefile` | Geracao e compilacao |

## Mensagens de erro

Os diagnosticos vao para a saida de erros e o programa retorna 1:

```text
ERRO LEXICO: ``lexema'' - LINHA: X
ERRO SINTATICO: token inesperado ``token'', esperado ``token'' - LINHA: X
ERRO SEMANTICO: identificador ``id'' - LINHA: X
  motivo: explicacao do erro
```

Quando o Bison nao informa um token esperado especifico, o campo `esperado`
traz `token valido`. No fim da entrada, o token inesperado aparece como `EOF`.

## Linguagem implementada

- Palavras-chave: `else`, `if`, `int`, `return`, `void`, `while`.
- Identificadores: comecam com letra ASCII ou `_`, seguidos de letras, digitos ou `_`, com distincao de maiusculas/minusculas.
- Numeros: inteiros decimais entre 0 e INT_MAX da plataforma de compilacao.
- Variaveis inteiras, vetores de inteiros, parametros escalares e vetores.
- Funcoes com retorno `int` ou `void`, chamadas e recursao direta.
- Operadores `+ - * / < <= > >= == != =`.
- Blocos, atribuicoes, `if/else`, `while`, `return` e comandos vazios.
- Comentarios `/* ... */`, inclusive em varias linhas, sem aninhamento, e `//` ate o fim da linha.

Seguindo a C- original, os nomes devem ser declarados antes do uso. Uma funcao
ja esta visivel dentro do proprio corpo. Nao ha prototipos nem recursao mutua
por chamadas a funcoes declaradas posteriormente.
A ultima declaracao deve ser `void main(void)`.
`input()` e uma funcao embutida sem parametros que devolve int;
`output(int)` recebe um inteiro e tem retorno void.
`main`, `input` e `output` chegam ao parser como identificadores comuns.

Variaveis e parametros nomeados nao podem ter tipo void. Vetores declarados
devem ter tamanho positivo. Parametros vetores sao declarados com `[]`.
O corpo externo de uma funcao compartilha o escopo dos parametros; cada bloco
interno cria um escopo filho. Um bloco interno pode ocultar um nome externo.

Nao fazem parte dessa linguagem: float, strings, char, bool, for, break,
continue, ponteiros explicitos, operadores logicos ou menos unario.
Um valor negativo pode ser calculado, por exemplo, com `0 - 1`.
O comentario `//` e aceito como uma extensao a especificacao original da C-.
A regra de identificadores tambem foi ampliada: nomes como `valor_1` sao aceitos;
na especificacao original, identificadores contem somente letras.

## Como o compilador funciona

O fluxo principal esta no `main()` ao final de `parser.y`:

```text
arquivo.cm
    -> Flex: caracteres viram tokens
    -> Bison: tokens formam a AST
    -> Semantico + tabela: nomes, escopos e tipos sao verificados
    -> Impressao da tabela de simbolos
    -> Impressao da AST
    -> Geracao do codigo intermediario
```

### 1. Scanner: lexer.l

Cada regra tem um padrao e uma acao em C. Por exemplo:

```lex
"int"  { return T_INT; }
{ID}   { yylval.nome = copiarTexto(yytext); return T_ID; }
```

`yytext` e o lexema encontrado. `return` devolve a categoria do token ao Bison.
`yylval` leva dados adicionais: nome de identificador ou valor numerico.
O nome e copiado porque a memoria de `yytext` e reutilizada pelo scanner.
`YY_USER_ACTION` preenche a linha do token em `yylloc`; as colunas nao sao usadas.

O Flex prefere o maior trecho reconhecido. Em empate, prefere a primeira regra.
Por isso as palavras-chave aparecem antes dos identificadores: `int` e T_INT,
mas `inteiro` e um unico T_ID. Sequencias iniciadas por digitos e seguidas de
letras ou `_`, como `12abc`, sao rejeitadas.
`strtol` permite detectar numeros fora da faixa de int.

O estado exclusivo COMENTARIO descarta o conteudo entre `/*` e `*/`.
Ao encontrar EOF nesse estado, o erro aponta para a linha de abertura.
Comentarios `//` sao descartados por uma regra que consome ate o fim da linha,
sem entrar no estado COMENTARIO. A quebra de linha continua sendo contada pela
regra normal; o comentario tambem pode terminar diretamente no fim do arquivo.

### 2. Parser: parser.y

O Bison chama `yylex()` repetidamente. As regras verificam como os tokens podem
ser organizados e suas acoes criam nos da AST.

```bison
expressao: var T_ATRIB expressao { /* cria NO_ATRIB */ }
```

`$1`, `$2`, `$3` representam os valores dos elementos da regra.
`$$` representa o resultado da regra. Com `%locations`, `@1.first_line`
representa a linha do primeiro elemento. As linhas sao guardadas no momento
correto, mesmo quando a construcao ocupa varias linhas.

`termo` organiza multiplicacao/divisao e `soma_expressao` organiza soma/subtracao.
Essa estrutura faz `a + b * c` ser interpretado como `a + (b * c)`.
O else pertence ao if mais proximo que ainda pode recebe-lo, resolvido por
precedencia. As regras com `error` permitem continuar em um ponto e virgula.

### 3. Arvore sintatica abstrata: ast.h e ast.c

Um `No` guarda categoria, linha, nome/numero/operador, ate tres filhos e um irmao.
Os filhos representam partes internas da construcao. Os irmaos formam listas,
como declaracoes, parametros, comandos e argumentos.

| Tipo de no | filho[0] | filho[1] | filho[2] |
|---|---|---|---|
| NO_DECL_FUN | parametros | corpo | vazio |
| NO_BLOCO | declaracoes locais | comandos | vazio |
| NO_IF | condicao | entao | senao |
| NO_WHILE | condicao | corpo | vazio |
| NO_RETURN | valor opcional | vazio | vazio |
| NO_ATRIB / NO_OP | esquerda | direita | vazio |
| NO_ID indexado | indice | vazio | vazio |
| NO_CHAMADA | argumentos | vazio | vazio |

`novoNo()` cria um registro zerado. `novoNoNum()` e `novoNoOp()` preenchem casos
comuns. `adicionarIrmao()` acrescenta a uma lista. `imprimirArvore()` percorre
filhos e irmaos recursivamente. `liberarArvore()` libera os nos e os nomes.
O campo `simbolo` e preenchido pelo semantico e aponta para a declaracao resolvida.

### 4. Tabela de simbolos: tabela.h e tabela.c

Um Simbolo registra nome, tipo, categoria, linha, escopo e informacoes de vetor.
Tambem aponta para o no de declaracao, para consultar parametros de uma funcao.

Um Escopo possui id, nome e ponteiro para o pai. `buscarNoEscopo()` procura
apenas no escopo recebido: isso detecta duplicacoes. `buscarSimbolo()` procura
no escopo atual e sobe pelos pais: isso resolve usos de nomes.

```c
int x;
void main(void) {
    int x;
    x = 2;
}
```

Os dois x sao diferentes. O uso dentro de main fica ligado ao x local.
O campo `nome_codigo` acrescenta o escopo: por exemplo, `x@s0` e `x@s1`.
Assim, o codigo intermediario tambem preserva a distincao.
Todos os registros permanecem guardados para a impressao completa ao final.
As embutidas input/output aparecem com linha 0, pois nao vieram de uma declaracao
do arquivo. `liberarTabela()` libera os registros depois da geracao.

### 5. Analise semantica: semantico.c

`analisarSemantica()` percorre as declaracoes na ordem do programa e cria escopos.
Para uma funcao, registra o nome antes de visitar o corpo, permitindo recursao.
Registra parametros e locais e depois visita cada comando e expressao.

As expressoes podem resultar em inteiro, void, referencia a vetor ou erro.
Operacoes, atribuicoes, indices e condicoes exigem os tipos apropriados.
Um vetor inteiro sem indice pode ser passado a um parametro vetor, mas nao pode
ser atribuido como se fosse um inteiro ou enviado a output.

As chamadas conferem se o nome e uma funcao e se a quantidade e os tipos dos
argumentos correspondem aos parametros. Os returns sao comparados ao tipo da
funcao. Funcoes int nao podem alcancar o final sem devolver um valor.
A verificacao de fluxo e estrutural, reconhecendo tambem condicoes constantes;
ela nao tenta demonstrar relacoes arbitrarias entre condicoes com variaveis.

Ao detectar um erro, imprime identificador, linha e uma explicacao do motivo.
O resultado de `analisarSemantica()` e a quantidade de erros encontrados.
O main so chama o gerador se essa quantidade for zero.

Variaveis globais e locais declaradas sem nenhuma referencia geram erro semantico
na linha da declaracao. O campo `usada` do simbolo registra leituras, atribuicoes,
acessos a vetores e passagem de vetores como argumentos. Apenas declarar nao
conta como uso; atribuir um valor ja conta. A verificacao acontece ao final da
analise, quando todas as funcoes foram visitadas, e somente se nao houve outros
erros, para evitar diagnosticos em cascata. Cada simbolo tem sua propria marca,
inclusive quando outro escopo declara o mesmo nome. Essa regra nao exige uso
de parametros ou funcoes, incluindo as embutidas input e output.

### 6. Codigo de tres enderecos: codigo.c

`gerarCodigo()` percorre as funcoes. `gerarComando()` trata blocos, if, while
e return. `gerarExpr()` emite instrucoes e devolve o nome do lugar que contem
o resultado. As subexpressoes sao calculadas antes da operacao que as utiliza.

Para `x = 2 + 3 * 4`, por exemplo:

```text
t1 = 3 * 4
t2 = 2 + t1
x@s1 = t2
```

Os nomes t1, t2 etc. sao temporarios. L1, L2 etc. sao rotulos de desvio.
Um while coloca um rotulo antes do teste, desvia para o fim se a condicao for
zero e volta ao inicio depois do corpo. Um if usa saltos para selecionar o ramo.

Convencoes do IR:

| Instrucao | Significado |
|---|---|
| entry main | funcao inicial |
| global x@s0 / local x@s1 | reserva de variavel |
| global v@s0[10] / local v@s1[10] | reserva de vetor |
| func soma: / endfunc | limites de uma funcao |
| receive a@s1 / receive v@s1[] | parametros recebidos em ordem |
| param valor | argumento enviado |
| t1 = call soma, 2 | chamada com dois argumentos e resultado |
| call f, 0 | chamada cujo resultado e descartado |
| t1 = input / output t1 | entrada e saida |
| return / return t1 | termino da funcao, com valor opcional |
| ifFalse t1 goto L1 / goto L1 | desvios |

Parametros escalares sao passados por valor; vetores, por referencia.
Indices do IR contam elementos, nao bytes. Cada chamada possui seu proprio
ambiente de variaveis locais e temporarios, inclusive em chamadas recursivas.
Argumentos e operandos sao avaliados da esquerda para a direita. Leituras de
escalares sao guardadas em temporarios antes de avaliar outras subexpressoes:
isso preserva o primeiro x em `x + (x = 2)`.
Um return implicito e emitido ao final das funcoes void.
O gerador nao aplica otimizacoes.

## Exemplo do caminho completo

```c
void main(void) {
    int x;
    x = 2 + 3;
    output(x);
}
```

1. Flex reconhece as palavras-chave, os nomes, os numeros e os delimitadores.
2. Bison reconhece uma funcao, uma declaracao, uma atribuicao e uma chamada.
3. A AST guarda esses elementos; a soma possui os filhos 2 e 3.
4. A tabela registra main global e x no escopo da funcao.
5. O semantico liga o uso de x a declaracao e verifica que output recebe int.
6. O gerador emite a soma, a atribuicao e a saida usando o nome unico de x.

Se x nao tivesse sido declarado, o passo 5 emitiria erro e o passo 6 nao ocorreria.

Saida real desse programa (a tabela usa a linha de cada declaracao):

```text
===== TABELA DE SIMBOLOS =====
NOME | TIPO | CATEGORIA | ESCOPO | PAI | LINHA | DETALHES
input | int | funcao | global#0 | -1 | 0 | embutida | parametros: ()
output | void | funcao | global#0 | -1 | 0 | embutida | parametros: (int)
main | void | funcao | global#0 | -1 | 1 | parametros: ()
x | int | variavel | main#1 | 0 | 2 | x@s1

===== ARVORE SINTATICA =====
Funcao: void main
  Bloco
    Variavel: int x
    Atribuicao
      Id: x
      Operador: +
        Numero: 2
        Numero: 3
    Chamada: output
      Id: x

===== CODIGO INTERMEDIARIO =====
entry main
func main:
local x@s1
t1 = 2 + 3
x@s1 = t1
t2 = x@s1
output t2
return
endfunc
```

## Limites da analise

Nao ha verificacao completa de acesso a vetores em tempo de execucao nem analise
de variaveis nao inicializadas. Esses pontos nao fazem parte das verificacoes
estaticas minimas implementadas.

## Arquivos gerados e autoria

`parser.tab.c`, `parser.tab.h` e `scanner.c` sao gerados por Bison/Flex.
Edite `parser.y` e `lexer.l` e depois recompile; alteracoes manuais nos arquivos
gerados sao perdidas na proxima geracao. Esses arquivos e o executavel ja eram
versionados no repositorio original e foram atualizados nesta versao.

`util.c` fornece alocacao verificada e copia de textos em C padrao.
O main libera a tabela e a AST ao terminar uma compilacao analisada.