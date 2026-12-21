# Aula 82: Interface e implementação

## Nesta aula

- Separar o que o módulo oferece do que esconde
- Interface: o .h, com um tipo incompleto
- Implementação: a struct só existe no .c
- Quem usa o módulo não mexe nos campos

## Código da aula

Arquivos construídos no vídeo: [`placar.h`](placar.h), [`main.c`](main.c), [`main_direto.c`](main_direto.c), [`placar.c`](placar.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Faça o módulo Contador, com tipo opaco
2. Funções: criar, incrementar, valor, liberar
3. Mostre que o main não acessa o campo
4. Troque int por long no .c, sem mexer no main
