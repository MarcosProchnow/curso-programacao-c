# Aula 95: Heap e fila de prioridade

## Nesta aula

- Fila de prioridade: sai primeiro o mais urgente
- Heap: uma árvore guardada dentro de um vetor
- Subir ao inserir, descer ao remover
- Inserir e remover em log de n passos

## Código da aula

Arquivos construídos no vídeo: [`heap.c`](heap.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva heap_topo: ver o menor, sem remover
2. Inverta a regra: um heap de máximo
3. Ordene um vetor: insira tudo e remova tudo
4. Guarde também um número de chegada, e desempate
