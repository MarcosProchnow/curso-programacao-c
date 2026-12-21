# Aula 62: Arrays e ponteiros

## Nesta aula

- O nome do vetor é o endereço do primeiro elemento
- Aritmética de ponteiros: p + 2
- v[i] e *(v + i) são a mesma coisa
- Percorrer com ponteiros, e o que muda no sizeof

## Código da aula

[`vetor.c`](vetor.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Percorra um vetor de 6 doubles com um ponteiro
2. Escreva maior(const...) com percurso por ponteiro
3. Inverta um vetor com dois ponteiros: início e fim
4. Compare com a versão por índices
