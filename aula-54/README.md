# Aula 54: Aprofundamento: arquivos binários

## Nesta aula

- Diferença entre arquivo de texto e binário
- Gravar uma lista inteira com fwrite
- Ler de volta com fread
- Quando o binário vale a pena, e quando não

## Código da aula

Arquivos construídos no vídeo: [`binario.c`](binario.c).

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Grave 5 alunos em um arquivo binário
2. Leia de volta e mostre os alunos
3. Confira o tamanho do arquivo com wc -c
4. Acrescente idade e releia o arquivo antigo
