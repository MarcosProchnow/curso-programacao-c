# Aula 31: Escopo, tempo de vida local e static

## Nesta aula

- Escopo: onde um nome existe
- Variáveis locais e blocos
- Tempo de vida de uma variável
- static: a variável que se lembra

## Código da aula

[`escopo.c`](escopo.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva uma função que conta quantas vezes foi chamada
2. Use static
3. Chame cinco vezes e mostre o contador
4. Tire o static e compare
