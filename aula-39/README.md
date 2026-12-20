# Aula 39: Acesso fora dos limites e AddressSanitizer

## Nesta aula

- O que acontece com um índice fora do vetor
- Por que o compilador não avisa
- Compilar com -fsanitize=address
- Ler o relatório do AddressSanitizer

## Código da aula

[`fora.c`](fora.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva o programa com o erro de uma unidade
2. Rode com o AddressSanitizer e leia o relatório
3. Tente também escrever em notas[5]
4. Corrija e rode de novo, sem relatório
