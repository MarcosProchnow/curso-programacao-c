# Aula 53: Erros de leitura e escrita

## Nesta aula

- O que pode dar errado com arquivos
- Conferir o resultado do fopen
- Mostrar o motivo com perror
- Ignorar linhas corrompidas sem travar

## Código da aula

Arquivos construídos no vídeo: [`erros.c`](erros.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. carregar_alunos trata o arquivo ausente
2. Ignore e avise as linhas com formato errado
3. Escreva salvar_alunos que devolve 1 ou 0
4. Crie à mão um arquivo com defeito e teste
