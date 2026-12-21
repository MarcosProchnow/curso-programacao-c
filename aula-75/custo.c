#include <stdio.h>
#include <stdlib.h>

long linear_pior(const int *v, long n, int alvo)
{
    long comparacoes = 0;
    for (long i = 0; i < n; i++)
    {
        comparacoes++;
        if (v[i] == alvo)
        {
            break;
        }
    }
    return comparacoes;
}

long binaria_pior(const int *v, long n, int alvo)
{
    long comparacoes = 0;
    long baixo = 0;
    long alto = n - 1;
    while (baixo <= alto)
    {
        long meio = baixo + (alto - baixo) / 2;
        comparacoes++;
        if (v[meio] < alvo)
        {
            baixo = meio + 1;
        }
        else
        {
            alto = meio - 1;
        }
    }
    return comparacoes;
}

long pares(long n)
{
    long contagem = 0;
    for (long i = 0; i < n; i++)
    {
        for (long j = i + 1; j < n; j++)
        {
            contagem++;
        }
    }
    return contagem;
}

int main(void)
{
    long tamanhos[4] = {10, 1000, 100000, 1000000};

    printf("%10s %10s %10s\n", "n", "linear", "binaria");
    for (int k = 0; k < 4; k++)
    {
        long n = tamanhos[k];
        int *v = malloc((size_t)n * sizeof *v);
        if (v == NULL)
        {
            return 1;
        }
        for (long i = 0; i < n; i++)
        {
            v[i] = (int)(2 * i);
        }
        printf("%10ld %10ld %10ld\n", n, linear_pior(v, n, -1), binaria_pior(v, n, -1));
        free(v);
    }

    printf("\n%10s %12s\n", "n", "pares");
    printf("%10d %12ld\n", 10, pares(10));
    printf("%10d %12ld\n", 100, pares(100));
    printf("%10d %12ld\n", 1000, pares(1000));
    printf("%10d %12ld\n", 10000, pares(10000));
    return 0;
}
