# Aula 44: Converter texto em número com strtol

## Nesta aula

- Converter texto em número
- strtol: converte e informa onde parou
- Detectar entrada que não é número
- Detectar número grande demais

## Código da aula

[`numero.c`](numero.c) é o programa que construímos no vídeo.

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Leia uma idade com fgets e strtol
2. Recuse texto, texto depois do número e estouro
3. Recuse idades negativas ou maiores que 150
4. Teste com 42, 12abc, abc e 99999999999999999999
