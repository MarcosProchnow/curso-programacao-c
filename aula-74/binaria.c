#include <stdio.h>

int buscar_binaria(const int *v, int n, int alvo, int *comparacoes)
{
    int baixo = 0;
    int alto = n - 1;
    *comparacoes = 0;
    while (baixo <= alto)
    {
        int meio = baixo + (alto - baixo) / 2;
        (*comparacoes)++;
        if (v[meio] == alvo)
        {
            return meio;
        }
        if (v[meio] < alvo)
        {
            baixo = meio + 1;
        }
        else
        {
            alto = meio - 1;
        }
    }
    return -1;
}

void procurar(const int *v, int n, int alvo)
{
    int c;
    int pos = buscar_binaria(v, n, alvo, &c);
    printf("alvo %3d: posicao %2d, %d comparacoes\n", alvo, pos, c);
}

int main(void)
{
    int v[16] = {3, 7, 10, 19, 25, 31, 42, 47, 55, 61, 70, 77, 88, 91, 95, 99};

    procurar(v, 16, 47);
    procurar(v, 16, 3);
    procurar(v, 16, 99);
    procurar(v, 16, 1);
    procurar(v, 16, 100);
    procurar(v, 16, 50);
    procurar(v, 1, 3);
    procurar(v, 0, 3);

    int baguncado[8] = {42, 7, 19, 3, 88, 25, 61, 10};
    procurar(baguncado, 8, 10);
    return 0;
}
