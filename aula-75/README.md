# Aula 75: Notação O na prática

## Nesta aula

- Como o custo cresce quando n cresce
- A notação O: uma linguagem para o crescimento
- Comparar a busca linear com a binária
- Laços aninhados: o custo cresce com o quadrado

## Código da aula

[`custo.c`](custo.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Meça a busca linear com n = 100, 10 mil e 1 milhão
2. Meça o contador de pares com n = 100, 200 e 400
3. Classifique: soma de um vetor; acessar v[i]; dois laços
4. Quantas vezes dobrar 1 milhão até chegar a 1?
