# Aula 15: Testes automáticos e Git

## Nesta aula

- Testar sem digitar tudo de novo
- Redirecionar a entrada com <
- Comparar com o esperado: diff e make test
- Salvar o trabalho com Git

## Código da aula

[`soma.c`](soma.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Faça o programa ler dois números e mostrar o produto
2. Crie entrada.txt e esperado.txt
3. Rode make test até aparecer ok
4. Faça um commit com uma mensagem clara
