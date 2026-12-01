# Atalhos para o script portavel; tambem funciona sem Make.
# Windows: mingw32-make     Linux: make PYTHON=python3
PYTHON ?= python

.PHONY: all clean

all:
	$(PYTHON) build.py

clean:
	$(PYTHON) build.py --clean
