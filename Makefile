# Makefile do compilador C-
# Windows (MinGW): mingw32-make        Linux: make

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
FONTES = parser.tab.c scanner.c ast.c codigo.c tabela.c semantico.c util.c
CABECALHOS = parser.tab.h ast.h codigo.h tabela.h semantico.h util.h

ifeq ($(OS),Windows_NT)
    BISON = win_bison
    FLEX = win_flex
else
    BISON = bison
    FLEX = flex
endif

# O Bison cria dois arquivos na mesma chamada; evita geracoes simultaneas.
.NOTPARALLEL:

all: compilador.exe

compilador.exe: $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) $(FONTES) -o compilador.exe

# O Bison gera o parser.tab.c e o parser.tab.h.
parser.tab.c parser.tab.h: parser.y
	$(BISON) -Wall -Werror -d parser.y

# O Flex gera o scanner.c.
scanner.c: lexer.l parser.tab.h
	$(FLEX) -oscanner.c lexer.l

# Apaga somente os arquivos gerados.
clean:
ifeq ($(OS),Windows_NT)
	powershell -NoProfile -Command "Get-Item -LiteralPath 'compilador.exe','parser.tab.c','parser.tab.h','scanner.c','tabela.o' -ErrorAction SilentlyContinue | Remove-Item -Force -ErrorAction Stop; Write-Output 'Limpeza concluida.'"
else
	rm -f compilador.exe parser.tab.c parser.tab.h scanner.c tabela.o
endif

.PHONY: all clean
