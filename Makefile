# Atalhos para o script portavel; tambem funciona sem Make.
# Windows: mingw32-make teste     Linux: make teste PYTHON=python3
PYTHON ?= python

.PHONY: all teste clean

all:
	$(PYTHON) build.py

teste:
	$(PYTHON) build.py --test

clean:
	$(PYTHON) build.py --clean
