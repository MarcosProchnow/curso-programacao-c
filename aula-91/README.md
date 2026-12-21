# Aula 91: Árvores gerais com lista de filhos

## Nesta aula

- Árvore geral: cada nó com qualquer número de filhos
- Representação: primeiro filho e próximo irmão
- Adicionar filhos e mostrar a hierarquia com recuo
- Contar e liberar a árvore inteira

## Código da aula

Arquivos construídos no vídeo: [`pastas.c`](pastas.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva buscar(raiz, nome): devolve o nó, ou NULL
2. Escreva altura(raiz): níveis da árvore
3. Escreva folhas(raiz): nós sem filhos
4. Monte uma árvore de pastas e teste as três
