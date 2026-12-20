# Aula 56: Makefile e compilação separada

## Nesta aula

- Por que o comando de compilação cansa
- Escrever um Makefile com regras
- Compilar cada arquivo em separado
- make, make test e make clean

## Código da aula

Arquivos construídos no vídeo: [`Makefile`](Makefile), [`main.c`](main.c), [`chamados.c`](chamados.c), [`chamados.h`](chamados.h), [`testes.c`](testes.c).

Para compilar e testar, use `make` e `make test` no terminal, na pasta da aula.

## Seu desafio

1. Escreva um Makefile para o programa de alunos
2. Uma regra para cada .o, com o .h
3. Rode make, make de novo, e depois touch no .c
4. Acrescente make test e make clean
