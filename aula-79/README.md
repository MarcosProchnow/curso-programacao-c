# Aula 79: Quick sort e qsort

## Nesta aula

- Quick sort: pivô e partição
- Quando o quick sort é lento
- qsort: a ordenação da biblioteca padrão
- Escrever o comparador do qsort

## Código da aula

[`quick.c`](quick.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Ordene um vetor de 20 inteiros com qsort
2. Escreva o comparador decrescente, sem usar a subtração
3. Ordene a turma por nota e, no empate, por nome
4. Meça as comparações do quick com 2000, 4000 e 8000 ordenados
