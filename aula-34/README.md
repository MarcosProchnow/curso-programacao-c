# Aula 34: Pré-processador: include e define

## Nesta aula

- O que é o pré-processador
- #include: copiar um arquivo
- #define: dar nome a um valor
- Ver o resultado com clang -E

## Código da aula

[`preprocessador.c`](preprocessador.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Defina TAMANHO com o valor 8
2. Use em um laço e em uma mensagem
3. Mude o valor em um lugar
4. Veja o resultado com clang -E
