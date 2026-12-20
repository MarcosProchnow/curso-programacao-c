# Aula 26: Números aleatórios com rand e srand

## Nesta aula

- rand sorteia números
- srand escolhe a semente
- Sortear em um intervalo
- Simular dado, contagem e moeda

## Código da aula

[`sorteio.c`](sorteio.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Sorteie números de 1 a 100
2. Rode duas vezes com semente fixa e compare
3. Rode duas vezes com time, esperando 1 segundo
4. Conte quantas vezes sai cara em 100 moedas
