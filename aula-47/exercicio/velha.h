#ifndef VELHA_H
#define VELHA_H

/* Tabuleiro 3 x 3 de caracteres: 'X', 'O' ou ' ' (casa vazia).
   Linhas e colunas vão de 0 a 2. */

/* 1 se a casa existe e está vazia; 0 caso contrário. */
int jogada_valida(char tab[3][3], int linha, int coluna);

/* 'X' ou 'O' se esse jogador completou uma linha, coluna ou diagonal; ' ' se ninguém venceu. */
char vencedor(char tab[3][3]);

/* 1 se não há casa vazia e ninguém venceu; 0 caso contrário. */
int empate(char tab[3][3]);

#endif
