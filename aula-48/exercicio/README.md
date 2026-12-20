# Exercício 10: Analisador de texto

`main.c` lê uma linha do teclado e mostra três números. Falta escrever, em `textos.c`, as funções que contam.

## Contrato das funções (`textos.h`)

```c
int contar_palavras(const char texto[]);
int contar_letras(const char texto[]);
int tamanho_maior_palavra(const char texto[]);
```

- Palavra é uma sequência de caracteres que não são espaço, tabulação (`'\t'`) nem quebra de linha (`'\n'`). A pontuação faz parte da palavra.
- `contar_palavras`: espaços repetidos não criam palavras. Texto vazio ou só com espaços dá 0.
- `contar_letras`: conta só `A` a `Z` e `a` a `z`.
- `tamanho_maior_palavra`: tamanho da maior palavra, ou 0 se não houver palavra.

## Entregas

1. `contar_palavras`
2. `contar_letras`
3. `tamanho_maior_palavra`

O `main.c` já protege contra linha longa: lê no máximo 1023 caracteres e avisa. Você só escreve as funções.

## Compilar, testar e executar

```bash
make test
```

```bash
make analisador && echo "  ola    mundo  " | ./analisador
```
