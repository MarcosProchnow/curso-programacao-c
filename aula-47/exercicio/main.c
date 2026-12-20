#include <stdio.h>

#include "velha.h"

static void mostrar(char tab[3][3])
{
    printf("\n");
    for (int i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c\n", tab[i][0], tab[i][1], tab[i][2]);
        if (i < 2)
        {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int main(void)
{
    char tab[3][3];
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            tab[i][j] = ' ';
        }
    }

    char vez = 'X';
    while (1)
    {
        mostrar(tab);
        printf("Jogador %c, linha e coluna (0 a 2): ", vez);

        int linha;
        int coluna;
        if (scanf("%d %d", &linha, &coluna) != 2)
        {
            printf("Entrada encerrada.\n");
            return 1;
        }
        if (!jogada_valida(tab, linha, coluna))
        {
            printf("Jogada invalida.\n");
            continue;
        }

        tab[linha][coluna] = vez;

        char v = vencedor(tab);
        if (v != ' ')
        {
            mostrar(tab);
            printf("%c venceu!\n", v);
            return 0;
        }
        if (empate(tab))
        {
            mostrar(tab);
            printf("Empate.\n");
            return 0;
        }
        vez = (vez == 'X') ? 'O' : 'X';
    }
}
