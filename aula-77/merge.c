#include <stdio.h>
#include <stdlib.h>

void intercalar(int *v, int *aux, int inicio, int meio, int fim)
{
    int i = inicio;
    int j = meio;
    int k = inicio;
    while (i < meio && j < fim)
    {
        if (v[i] <= v[j])
        {
            aux[k++] = v[i++];
        }
        else
        {
            aux[k++] = v[j++];
        }
    }
    while (i < meio)
    {
        aux[k++] = v[i++];
    }
    while (j < fim)
    {
        aux[k++] = v[j++];
    }
    for (k = inicio; k < fim; k++)
    {
        v[k] = aux[k];
    }
    printf("intercalou [%d,%d) e [%d,%d):", inicio, meio, meio, fim);
    for (k = inicio; k < fim; k++)
    {
        printf(" %d", v[k]);
    }
    printf("\n");
}

void ordenar_trecho(int *v, int *aux, int inicio, int fim)
{
    if (fim - inicio < 2)
    {
        return;
    }
    int meio = inicio + (fim - inicio) / 2;
    ordenar_trecho(v, aux, inicio, meio);
    ordenar_trecho(v, aux, meio, fim);
    intercalar(v, aux, inicio, meio, fim);
}

int merge_sort(int *v, int n)
{
    int *aux = malloc((size_t)n * sizeof *aux);
    if (aux == NULL)
    {
        return 0;
    }
    ordenar_trecho(v, aux, 0, n);
    free(aux);
    return 1;
}

int main(void)
{
    int v[8] = {5, 2, 9, 1, 7, 3, 8, 4};

    if (!merge_sort(v, 8))
    {
        printf("Sem memoria\n");
        return 1;
    }
    printf("ordenado:");
    for (int i = 0; i < 8; i++)
    {
        printf(" %d", v[i]);
    }
    printf("\n");
    return 0;
}
