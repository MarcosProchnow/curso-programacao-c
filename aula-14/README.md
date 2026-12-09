# Aula 14: Conversões de tipo

## Nesta aula

- Conversão implícita: o que o compilador faz sozinho
- Quando se perde informação
- Conversão explícita: o cast
- A média e o percentual certos

## Código da aula

[`conversoes.c`](conversoes.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Leia três notas inteiras e mostre a média com 2 casas
2. Leia quantos acertos e quantas questões; mostre o percentual
3. Converta 7.9 para int de duas formas: guardando e com cast
4. Mostre (double) 7 / 2 e (double)(7 / 2)
