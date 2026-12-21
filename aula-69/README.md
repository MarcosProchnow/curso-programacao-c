# Aula 69: Comportamento indefinido

## Nesta aula

- O que é comportamento indefinido
- Estouro, limites, divisão por zero, deslocamento
- Por que funciona hoje e falha amanhã
- UBSan: o sanitizador de comportamento indefinido

## Código da aula

[`indefinido.c`](indefinido.c) é o programa que construímos no vídeo.

Compile com `-fsanitize=undefined`.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.
