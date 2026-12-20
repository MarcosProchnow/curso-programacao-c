# Aula 35: Aprofundamento: macros com parâmetros

## Nesta aula

- Macros com parâmetros
- Parecem funções, mas só trocam texto
- O erro clássico dos parênteses
- Quando preferir uma função

## Código da aula

[`macros.c`](macros.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva a macro DOBRO(x) sem parênteses
2. Teste DOBRO(2 + 3) * 2
3. Corrija com parênteses
4. Compare com uma função dobro
