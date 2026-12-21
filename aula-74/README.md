# Aula 74: Busca binária

## Nesta aula

- Busca binária: dividir o vetor ao meio
- Exige o vetor ordenado pela chave buscada
- Os limites: baixo, alto e meio
- Testar as bordas: começo, fim, ausente e vazio

## Código da aula

[`binaria.c`](binaria.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva buscar_binaria e teste as 7 bordas
2. Conte as comparações para n = 8, 16 e 32
3. Mostre o vetor baguncado falhando
4. Escreva uma versão recursiva, com baixo e alto
