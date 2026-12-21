# Aula 73: Busca linear e noção de custo

## Nesta aula

- Procurar um valor em um vetor
- A busca linear: do início ao fim
- Contar comparações: o custo
- Melhor caso, pior caso e valor ausente

## Código da aula

[`busca.c`](busca.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva buscar_ultima, que devolve a última ocorrência
2. Conte as comparações em cada caso
3. Escreva contar_ocorrencias(v, n, alvo)
4. Procure uma string em um vetor de strings
