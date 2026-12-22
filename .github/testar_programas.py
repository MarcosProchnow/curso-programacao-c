"""Compila e executa os programas da pasta livro/, com as entradas da tabela do README.

Uso: python3 .github/testar_programas.py COMPILADOR [valgrind]
Um aviso do compilador, um erro dos sanitizadores ou do Valgrind conta como falha.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

LIVRO = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "livro")
FLAGS = "-std=c17 -Wall -Wextra -Wpedantic -g".split()
ARGUMENTOS = {"apendice/eco.c": ["um", "dois"]}


def entradas():
    with open(os.path.join(LIVRO, "README.md"), encoding="utf-8") as f:
        linhas = re.findall(r"^\| \[`[^`]+`\]\(([^)]+\.c)\) \| .*? \| (.*?) \|$", f.read(), flags=re.M)
    return {arquivo: "".join(v + "\n" for v in re.findall(r"`([^`]+)`", digite)) for arquivo, digite in linhas}


def matematica(fontes):
    """Quem usa <math.h> precisa de -lm no Linux, como explica a seção 2.6 do livro."""
    for fonte in fontes:
        with open(fonte, encoding="utf-8") as f:
            if "#include <math.h>" in f.read():
                return ["-lm"]
    return []


def testar(nome, fontes, entrada, compilador, valgrind):
    with tempfile.TemporaryDirectory() as pasta:
        programa = os.path.join(pasta, "programa")
        extra = [] if valgrind else ["-fsanitize=address,undefined"]
        r = subprocess.run([compilador, *FLAGS, *extra, *fontes, "-o", programa, *matematica(fontes)], capture_output=True, text=True)
        if r.returncode or r.stderr:
            return "não compilou sem avisos", r.stderr
        antes = ["valgrind", "-q", "--leak-check=full", "--error-exitcode=99"] if valgrind else []
        r = subprocess.run([*antes, programa, *ARGUMENTOS.get(nome, [])], input=entrada, capture_output=True, text=True, cwd=pasta, timeout=60)
        if r.returncode or "runtime error" in r.stderr or "Sanitizer" in r.stderr:
            return f"terminou com código {r.returncode}", r.stdout + r.stderr
        return None, r.stdout


def main():
    compilador, valgrind = sys.argv[1], "valgrind" in sys.argv[2:]
    digite, falhas, total = entradas(), 0, 0
    programas = [(os.path.relpath(c, LIVRO), [c]) for c in sorted(glob.glob(os.path.join(LIVRO, "*", "*.c")))]
    modulos = {"capitulo-06/contador": ["main.c", "contador.c"], "capitulo-09/pilha": ["main.c", "pilha.c"]}
    programas += [(m, [os.path.join(LIVRO, m, f) for f in fontes]) for m, fontes in modulos.items()]
    for nome, fontes in programas:
        total += 1
        erro, saida = testar(nome, fontes, digite.get(nome, ""), compilador, valgrind)
        print(f"=== {nome}: {'FALHOU, ' + erro if erro else 'ok'}\n{saida}", flush=True)
        falhas += erro is not None
    print(f"=== {total - falhas} de {total} programas passaram")
    sys.exit(falhas > 0)


if __name__ == "__main__":
    main()
