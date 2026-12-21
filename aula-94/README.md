# Aula 94: Desbalanceamento das árvores de busca

## Nesta aula

- A forma da árvore depende da ordem de inserção
- Valores em ordem: a árvore vira uma lista
- Medir a altura e os passos da busca
- A ideia das árvores balanceadas, como a AVL

## Código da aula

Arquivos construídos no vídeo: [`balanceio.c`](balanceio.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Rode o experimento com n = 100, 1000 e 5000
2. Mostre o log de n junto da altura embaralhada
3. Insira em ordem decrescente e compare
4. Pense: o que a ordem decrescente produz?
