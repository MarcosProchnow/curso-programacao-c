# Aula 67: Investigar acessos inválidos

## Nesta aula

- Acessos inválidos: fora do bloco, ou depois do free
- O erro que passa sem avisar
- AddressSanitizer: compilar com -fsanitize=address
- Ler o relatório e achar a linha

## Código da aula

[`invalido.c`](invalido.c) é o programa que construímos no vídeo.

Compile com `-fsanitize=address`.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva um laço com <= e provoque o erro
2. Compile com o AddressSanitizer e leia o relatório
3. Provoque um use-after-free e compare os relatórios
4. Corrija os dois e rode de novo, sem relatório
