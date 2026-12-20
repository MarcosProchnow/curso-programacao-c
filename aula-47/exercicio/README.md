# Exercício 09: Jogo da velha

O laço principal do jogo já está pronto em `main.c`. Falta escrever, em `velha.c`, as três funções que o jogo usa.

## Contrato das funções (`velha.h`)

```c
int jogada_valida(char tab[3][3], int linha, int coluna);
char vencedor(char tab[3][3]);
int empate(char tab[3][3]);
```

- O tabuleiro guarda `'X'`, `'O'` ou `' '` (casa vazia).
- `jogada_valida`: devolve 1 se a casa existe (linha e coluna de 0 a 2) e está vazia. Caso contrário, 0.
- `vencedor`: devolve `'X'` ou `'O'` se esse jogador completou uma linha, uma coluna ou uma diagonal. Se ninguém venceu, devolve `' '`.
- `empate`: devolve 1 se não há casa vazia e ninguém venceu. Caso contrário, 0.

## Entregas

1. `jogada_valida`
2. `vencedor`
3. `empate`

Faça uma entrega por vez e rode `make test` depois de cada uma.

## Compilar, testar e jogar

```bash
make test
```

```bash
make jogo && ./jogo
```
