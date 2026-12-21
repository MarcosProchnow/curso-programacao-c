# Aula 66: realloc e vetor dinâmico

## Nesta aula

- realloc muda o tamanho de um bloco
- O padrão seguro: ponteiro temporário
- Crescer dobrando a capacidade
- Um vetor dinâmico em uma struct

## Código da aula

[`cresce.c`](cresce.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva Lista com dados, tamanho e capacidade
2. Escreva adicionar, com o padrão seguro
3. Escreva liberar, que zera os campos
4. Leia números do teclado até o usuário digitar 0
