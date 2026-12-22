#!/bin/bash
# Testa as respostas do livro com os testes dos exercícios.
#
#   ./testar.sh PASTA...
#
# PASTA pode ser a pasta dos exercícios (exercicios/NN-nome),
# a raiz do repositório do curso (aula-NN/exercicio) ou a
# pasta de um exercício só. Cada exercício é copiado para uma
# pasta temporária: nada é alterado em PASTA nem aqui.
# Mostra uma linha por exercício e termina com 1 se algum
# falhar.

aqui=$(cd "$(dirname "$0")" && pwd)
if [ $# -eq 0 ]; then
    echo "uso: $0 PASTA..." >&2
    exit 2
fi
temp=$(mktemp -d) || exit 2
trap 'rm -rf "${temp:?}"' EXIT

# Executa os alvos de um exercício na pasta atual.
# -B compila tudo de novo, mesmo que haja um programa antigo.
conferir() {
    make -sB test || return 1
    for alvo in hanoi integracao jogo analisador agenda \
                estoque chamados; do
        if grep -q "^$alvo:" Makefile; then
            make -sB "$alvo" || return 1
        fi
    done
    grep -q '^vazamentos:' Makefile || return 0
    if command -v leaks > /dev/null; then
        make -sB vazamentos || return 1
    elif command -v valgrind > /dev/null; then
        # o alvo compila e só falha ao chamar o leaks
        make -sB vazamentos > /dev/null 2>&1
        valgrind -q --leak-check=full --error-exitcode=1 \
            ./testes_leaks || return 1
    else
        return 3
    fi
}

falhas=0
total=0

# Testa o exercício descrito em um README.md.
testar() {
    n=$(sed -n '1s/^# Exercício \([0-9][0-9]*\).*/\1/p' "$1")
    [ -n "$n" ] || return
    n=$(printf '%02d' "$((10#$n))")
    [ -d "$aqui/$n" ] || return
    pasta="$temp/$n"
    mkdir -p "$pasta"
    cp -R "$(dirname "$1")"/. "$pasta"

    # os exercícios 23 e 24 continuam os anteriores
    case $n in
        23) cp "$aqui"/22/*.c "$pasta" ;;
        24) cp "$aqui"/22/*.c "$aqui"/23/*.c "$pasta" ;;
    esac
    cp "$aqui/$n"/* "$pasta"

    (cd "$pasta" && conferir) > "$pasta.log" 2>&1
    codigo=$?
    total=$((total + 1))
    if grep -q 'warning:' "$pasta.log"; then
        codigo=4
    fi
    case $codigo in
        0) echo "$n ok" ; return ;;
        3) echo "$n ok, sem conferir vazamentos" ; return ;;
        4) echo "$n FALHOU: aviso do compilador" ;;
        *) echo "$n FALHOU" ;;
    esac
    falhas=$((falhas + 1))
    # sem a lista de bibliotecas que o leaks imprime
    grep -v '^ *0x' "$pasta.log" | tail -n 15
}

for base in "$@"; do
    for leia in "$base"/README.md "$base"/*/README.md \
                "$base"/*/exercicio/README.md; do
        if [ -f "$leia" ]; then
            testar "$leia"
        fi
    done
done

echo "$((total - falhas)) de $total passaram"
[ $total -gt 0 ] && [ $falhas -eq 0 ]
