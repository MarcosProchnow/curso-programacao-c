# Aula 64: Tempo de vida: pilha e heap

## Nesta aula

- A pilha: onde ficam as variáveis locais
- A vida de uma variável local acaba com a função
- O ponteiro pendente: aponta para o que já morreu
- static e o heap: duas formas de durar mais

## Código da aula

[`vida.c`](vida.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Função que devolve o endereço de uma local
2. Leia o aviso do compilador
3. Corrija com static e explique o efeito
4. Escreva, em uma frase, quem é dono de cada valor
