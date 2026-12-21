# Aula 61: Ponteiros como parâmetros

## Nesta aula

- Por que a função não altera as variáveis do main
- Receber ponteiros: trocar(int *a, int *b)
- Devolver mais de um resultado
- Ponteiro para struct e o operador ->

## Código da aula

[`troca.c`](troca.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva void dobrar(int *x), que dobra o valor
2. Escreva minmax, com dois parâmetros de saída
3. Escreva void zerar(Chamado *c), que zera os campos
4. Teste todas no main, passando endereços
