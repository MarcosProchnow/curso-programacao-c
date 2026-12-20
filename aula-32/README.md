# Aula 32: Pilha de chamadas no depurador

## Nesta aula

- O que é a pilha de chamadas
- Ver as chamadas com o depurador
- Navegar entre os quadros
- Ver as variáveis de cada função

## Código da aula

[`pilha.c`](pilha.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Crie uma função que chama outra
2. Ponto de parada na mais interna
3. Veja a pilha com bt
4. Use frame select e confira os valores
