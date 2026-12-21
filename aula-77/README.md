# Aula 77: Merge sort

## Nesta aula

- Dividir para conquistar
- Intercalar duas metades já ordenadas
- Merge sort: recursão com vetor auxiliar
- Custo O(n log n) e o preço em memória

## Código da aula

[`merge.c`](merge.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva merge_sort e teste: vazio, 1 elemento e repetidos
2. Ordene um vetor de 20 valores sorteados
3. Mostre que dois iguais mantêm a ordem original
4. Conte as comparações para n = 100 e n = 200
