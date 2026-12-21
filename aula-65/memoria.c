#include <stdio.h>
#include <stdlib.h>

int *criar_quadrados(size_t n)
{
    int *v = malloc(n * sizeof *v);
    if (v == NULL)
    {
        return NULL;
    }
    for (size_t i = 0; i < n; i++)
    {
        v[i] = (int)(i * i);
    }
    return v;
}

int main(void)
{
    size_t n = 6;
    int *q = criar_quadrados(n);
    if (q == NULL)
    {
        printf("Sem memoria\n");
        return 1;
    }
    for (size_t i = 0; i < n; i++)
    {
        printf("%d ", q[i]);
    }
    printf("\n");
    free(q);
    q = NULL;

    int *zeros = calloc(n, sizeof *zeros);
    if (zeros == NULL)
    {
        return 1;
    }
    for (size_t i = 0; i < n; i++)
    {
        printf("%d ", zeros[i]);
    }
    printf("\n");
    free(zeros);
    return 0;
}
