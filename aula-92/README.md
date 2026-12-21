# Aula 92: Árvore binária de busca: inserir e buscar

## Nesta aula

- Árvore binária de busca: a árvore ordenada
- A regra: menores à esquerda, maiores à direita
- Inserir sem repetir, e buscar descendo
- Em ordem: os valores saem crescentes

## Código da aula

Arquivos construídos no vídeo: [`busca.c`](busca.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva minimo(raiz) e maximo(raiz), sem recursão
2. Escreva contar_entre(raiz, a, b)
3. Inserir 10, 20, 30, 40, 50 e medir a altura
4. Compare com 30, 10, 50, 20, 40
