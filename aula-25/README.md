# Aula 25: Branches: experimentar sem quebrar o que funciona

## Nesta aula

- Branch: uma linha de trabalho paralela
- Criar um branch e experimentar
- Ver o que mudou com status, diff e log
- Mesclar com merge e apagar o branch

## Código da aula

[`ramos.c`](ramos.c) é o programa inicial, a versão estável.

## Comandos da aula

```bash
git status
git init -b main
git config user.name "Aluno"
git config user.email "aluno@example.com"
git status
git add ramos.c
git status
git commit -m "Versao estavel"
git log --oneline
git branch
git switch -c experimento
git branch
git diff
git commit -a -m "Mensagem experimental"
git log --oneline
git switch main
git merge experimento
git log --oneline
git branch -d experimento
```

## Compilar e executar

Abra a pasta no VS Code, abra o arquivo `.c` e use `Ctrl+Shift+B`: a tarefa em `.vscode/tasks.json` compila com `-std=c17 -Wall -Wextra -Wpedantic -g` e executa o programa.

## Seu desafio

1. Crie um branch novo a partir do main
2. Mude a mensagem, compile e use o git diff
3. Faça um commit e volte ao main
4. Faça o merge, confira o log e apague o branch
