# Aula 68: Investigar vazamentos

## Nesta aula

- Vazamento: bloco pedido e nunca devolvido
- O programa funciona, mas a memória não para de crescer
- macOS: leaks --atExit; Linux: valgrind
- Ler o relatório e zerá-lo

## Código da aula

[`vazamento.c`](vazamento.c) é o programa que construímos no vídeo.

Rode `leaks --atExit -- ./vazamento` no macOS (no Linux, use o Valgrind).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva copiar e o laço, sem liberar
2. Rode leaks e confira 3 leaks para 3 chamadas
3. Faça um return antecipado, e veja o vazamento
4. Zere o relatório
