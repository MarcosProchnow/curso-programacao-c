# Aula 63: const e void *

## Nesta aula

- const: a função promete não alterar
- const int *p e int *const p são diferentes
- void *: um ponteiro para qualquer tipo
- Escrever uma troca genérica com memcpy

## Código da aula

[`constante.c`](constante.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva contar_pares(const int *v, int n)
2. Tente alterar v[0] dentro dela e leia a mensagem
3. Troque dois chars e dois long com trocar_bytes
4. Mostre os bytes de um int, com const void *
