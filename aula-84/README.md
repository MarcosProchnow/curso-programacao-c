# Aula 84: Lista encadeada: remover e liberar

## Nesta aula

- Remover um nó: cabeça, meio e fim
- Religar a lista sem perder nenhum nó
- free no nó removido: sem vazamento
- Liberar a lista inteira, nó por nó

## Código da aula

Arquivos construídos no vídeo: [`lista.c`](lista.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Escreva remover_todos(cabeca, valor)
2. Escreva remover_inicio, que devolve o valor
3. Escreva inverter(cabeca): inverte os ponteiros
4. Rode cada uma com o AddressSanitizer e o leaks
