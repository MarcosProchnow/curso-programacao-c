# Aula 43: Ler texto com tamanho controlado

## Nesta aula

- Por que scanf com %s é perigoso
- fgets: ler uma linha com limite
- Tirar o fim de linha do texto
- strcspn e strlen

## Código da aula

[`texto.c`](texto.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Leia a cidade com fgets em um vetor de 20
2. Remova o fim de linha com strcspn
3. Mostre a cidade e o número de letras
4. Teste com um nome de 30 letras
