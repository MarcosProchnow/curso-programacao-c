# Aula 49: struct

## Nesta aula

- Agrupar dados de tipos diferentes
- Declarar uma struct e usar os campos
- Iniciar uma struct com chaves
- Passar e devolver structs em funções

## Código da aula

Arquivos construídos no vídeo: [`registro.c`](registro.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Declare a struct Aluno: nome, idade e nota
2. Preencha um aluno e mostre-o em uma função
3. Escreva criar_aluno, que devolve um aluno
4. Copie o aluno, mude a nota da cópia e confira
