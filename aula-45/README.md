# Aula 45: Funções de string e comparação

## Nesta aula

- strlen: o tamanho do texto
- strcmp: comparar strings
- strcpy e snprintf: copiar e montar texto
- Por que == não compara strings

## Código da aula

[`comparar.c`](comparar.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Leia dois nomes com fgets
2. Mostre se são iguais ou qual vem primeiro
3. Monte 'Sobrenome, Nome' com snprintf
4. Rode com o AddressSanitizer
