#include <stdio.h>

#define LINHAS 2
#define COLUNAS 3

void mostrar(int m[LINHAS][COLUNAS])
{
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            printf("%3d", m[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    int tabela[LINHAS][COLUNAS] = {{1, 2, 3}, {4, 5, 6}};
    mostrar(tabela);
    for (int i = 0; i < LINHAS; i++)
    {
        int soma = 0;
        for (int j = 0; j < COLUNAS; j++)
        {
            soma += tabela[i][j];
        }
        printf("Linha %d soma %d\n", i, soma);
    }
    return 0;
}
