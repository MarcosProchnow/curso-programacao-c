# Aula 40: Vetores como parâmetros

## Nesta aula

- Passar um vetor para uma função
- O tamanho vai junto, como outro parâmetro
- A função enxerga o vetor original
- const: prometer que não vai alterar

## Código da aula

[`vetorfuncao.c`](vetorfuncao.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva maior(const int v[], int n)
2. Escreva zerar(int v[], int n)
3. Escreva posicao(const int v[], int n, int x)
4. Teste com um vetor de 6 elementos
