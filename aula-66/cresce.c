#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *dados;
    size_t tamanho;
    size_t capacidade;
} Lista;

bool adicionar(Lista *l, int valor)
{
    if (l->tamanho == l->capacidade)
    {
        size_t nova = l->capacidade == 0 ? 2 : l->capacidade * 2;
        int *p = realloc(l->dados, nova * sizeof *p);
        if (p == NULL)
        {
            return false;
        }
        l->dados = p;
        l->capacidade = nova;
        printf("capacidade agora: %zu\n", nova);
    }
    l->dados[l->tamanho] = valor;
    l->tamanho++;
    return true;
}

int main(void)
{
    Lista l = {NULL, 0, 0};

    for (int i = 1; i <= 9; i++)
    {
        if (!adicionar(&l, i * 10))
        {
            printf("Sem memoria\n");
            free(l.dados);
            return 1;
        }
    }

    for (size_t i = 0; i < l.tamanho; i++)
    {
        printf("%d ", l.dados[i]);
    }
    printf("\n");

    free(l.dados);
    return 0;
}
