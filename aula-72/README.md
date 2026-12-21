# Aula 72: Recursão: caso base e pilha de chamadas

## Nesta aula

- Recursão: uma função que chama a si mesma
- O caso base: onde a chamada para
- A pilha: cada chamada tem as suas variáveis
- Sem caso base, a pilha estoura

## Código da aula

[`recursao.c`](recursao.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva soma_ate(n): 1 + 2 + ... + n, recursiva
2. Escreva potencia_simples(base, e), recursiva
3. Escreva contar_digitos(n), recursiva
4. Em cada uma, aponte o caso base e o recursivo
