#include <assert.h>
#include <stdio.h>

#include "velha.h"

static void limpar(char t[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            t[i][j] = ' ';
        }
    }
}

int main(void)
{
    char t[3][3];

    limpar(t);
    assert(jogada_valida(t, 0, 0));
    assert(jogada_valida(t, 2, 2));
    assert(!jogada_valida(t, 3, 0));
    assert(!jogada_valida(t, 0, 3));
    assert(!jogada_valida(t, -1, 1));
    assert(!jogada_valida(t, 1, -1));
    t[1][1] = 'X';
    assert(!jogada_valida(t, 1, 1));
    assert(jogada_valida(t, 1, 0));

    limpar(t);
    assert(vencedor(t) == ' ');
    t[0][0] = 'X';
    t[0][1] = 'X';
    assert(vencedor(t) == ' ');
    t[0][2] = 'X';
    assert(vencedor(t) == 'X');

    limpar(t);
    t[0][2] = 'O';
    t[1][2] = 'O';
    t[2][2] = 'O';
    assert(vencedor(t) == 'O');

    limpar(t);
    t[0][0] = 'X';
    t[1][1] = 'X';
    t[2][2] = 'X';
    assert(vencedor(t) == 'X');

    limpar(t);
    t[0][2] = 'O';
    t[1][1] = 'O';
    t[2][0] = 'O';
    assert(vencedor(t) == 'O');

    limpar(t);
    t[0][0] = 'X';
    t[0][1] = 'X';
    t[0][2] = 'O';
    assert(vencedor(t) == ' ');

    char cheio[3][3] = {{'X', 'O', 'X'}, {'X', 'O', 'O'}, {'O', 'X', 'X'}};
    assert(vencedor(cheio) == ' ');
    assert(empate(cheio));

    limpar(t);
    assert(!empate(t));

    char ganhou[3][3] = {{'X', 'X', 'X'}, {'O', 'O', 'X'}, {'O', 'X', 'O'}};
    assert(vencedor(ganhou) == 'X');
    assert(!empate(ganhou));

    printf("ok\n");
    return 0;
}
