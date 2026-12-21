# Aula 60: Endereços e ponteiros

## Nesta aula

- Todo valor mora em um endereço
- & devolve o endereço de uma variável
- int *p guarda um endereço: o ponteiro
- *p lê e altera o valor apontado

## Código da aula

[`ponteiro.c`](ponteiro.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Declare um double preco e um ponteiro para ele
2. Mostre preco, o endereço e *p
3. Altere o preço usando apenas o ponteiro
4. Um ponteiro NULL, conferido com if antes do uso
