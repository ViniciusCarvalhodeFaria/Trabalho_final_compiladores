"""Gera Flex/Bison, compila C e opcionalmente roda os testes (Python padrao)."""
import argparse
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent


def ferramenta(*nomes):
    for nome in nomes:
        caminho = shutil.which(nome)
        if caminho:
            return caminho
    raise RuntimeError("Ferramenta nao encontrada no PATH: " + " ou ".join(nomes))


def executar(comando):
    print("+ " + subprocess.list2cmdline([str(x) for x in comando]), flush=True)
    subprocess.run(comando, cwd=ROOT, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--test", action="store_true", help="compila e executa a suite")
    parser.add_argument("--clean", action="store_true", help="remove somente arquivos gerados")
    args = parser.parse_args()
    if args.clean:
        for nome in ("parser.tab.c", "parser.tab.h", "scanner.c", "compilador.exe", "tabela.o"):
            (ROOT / nome).unlink(missing_ok=True)
        return 0
    try:
        bison = ferramenta(*(("win_bison", "bison") if os.name == "nt" else ("bison", "win_bison")))
        flex = ferramenta(*(("win_flex", "flex") if os.name == "nt" else ("flex", "win_flex")))
        gcc = ferramenta(os.environ.get("CC", "gcc"))
        executar([bison, "-Wall", "-Werror", "-d", "parser.y"])
        executar([flex, "-o", "scanner.c", "lexer.l"])
        fontes = ["parser.tab.c", "scanner.c", "ast.c", "codigo.c", "tabela.c", "semantico.c", "util.c"]
        flags = shlex.split(os.environ.get("CFLAGS", "-std=c11 -Wall -Wextra -Werror"))
        executar([gcc, *flags, *fontes, "-o", "compilador.exe"])
        if args.test:
            executar([sys.executable, "tests/test_compilador.py"])
        return 0
    except (RuntimeError, OSError, subprocess.CalledProcessError) as exc:
        print("Falha na compilacao/testes: " + str(exc), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
