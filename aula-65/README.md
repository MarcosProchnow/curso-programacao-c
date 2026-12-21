# Aula 65: malloc, calloc e free

## Nesta aula

- malloc pede memória ao heap
- Sempre conferir NULL
- free devolve a memória
- calloc: memória já zerada

## Código da aula

[`memoria.c`](memoria.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Peça um vetor de 10 doubles com malloc e preencha-o
2. Escreva criar_vetor(n) e documente o dono
3. Compare malloc com calloc: leia antes de escrever
4. Libere tudo e confira que não há aviso
