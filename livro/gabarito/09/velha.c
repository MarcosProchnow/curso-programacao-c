#include "velha.h"

int jogada_valida(char tab[3][3], int linha, int coluna) {
    if (linha < 0 || linha > 2 || coluna < 0 || coluna > 2) {
        return 0;
    }
    return tab[linha][coluna] == ' ';
}

char vencedor(char tab[3][3]) {
    for (int i = 0; i < 3; i++) {
        /* linha i */
        if (tab[i][0] != ' ' && tab[i][0] == tab[i][1] &&
            tab[i][1] == tab[i][2]) {
            return tab[i][0];
        }
        /* coluna i */
        if (tab[0][i] != ' ' && tab[0][i] == tab[1][i] &&
            tab[1][i] == tab[2][i]) {
            return tab[0][i];
        }
    }

    /* as duas diagonais passam pelo centro */
    char centro = tab[1][1];
    if (centro != ' ') {
        if (tab[0][0] == centro && tab[2][2] == centro) {
            return centro;
        }
        if (tab[0][2] == centro && tab[2][0] == centro) {
            return centro;
        }
    }
    return ' ';
}

int empate(char tab[3][3]) {
    if (vencedor(tab) != ' ') {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tab[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}
