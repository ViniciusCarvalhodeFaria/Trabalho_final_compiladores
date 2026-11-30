# Makefile do compilador C-
# Windows (MinGW): mingw32-make        Linux: make

CC = gcc
FONTES = parser.tab.c scanner.c ast.c codigo.c

ifeq ($(OS),Windows_NT)
    APAGAR = del /Q
else
    APAGAR = rm -f
endif

all: compilador.exe

compilador.exe: $(FONTES) parser.tab.h ast.h codigo.h
	$(CC) $(FONTES) -o compilador.exe

# o Bison gera o parser.tab.c e o parser.tab.h
parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

# o Flex gera o scanner.c
scanner.c: lexer.l
	flex -oscanner.c lexer.l

# compila (se precisar) e roda o teste.cm
teste: compilador.exe
	"$(CURDIR)/compilador.exe" teste.cm

# apaga os arquivos gerados
clean:
	-$(APAGAR) compilador.exe parser.tab.c parser.tab.h scanner.c

.PHONY: all teste clean
