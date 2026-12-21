#include <stdio.h>

int buscar(const int *v, int n, int alvo, int *comparacoes)
{
    *comparacoes = 0;
    for (int i = 0; i < n; i++)
    {
        (*comparacoes)++;
        if (v[i] == alvo)
        {
            return i;
        }
    }
    return -1;
}

void procurar(const int *v, int n, int alvo)
{
    int c;
    int pos = buscar(v, n, alvo, &c);
    printf("alvo %2d: posicao %2d, %d comparacoes\n", alvo, pos, c);
}

int main(void)
{
    int v[8] = {42, 7, 19, 3, 88, 25, 61, 10};

    procurar(v, 8, 42);
    procurar(v, 8, 88);
    procurar(v, 8, 10);
    procurar(v, 8, 99);
    return 0;
}
