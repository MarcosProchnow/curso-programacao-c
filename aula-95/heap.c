#include <stdio.h>
#include <stdlib.h>

#define CAP 16

typedef struct
{
    int dados[CAP];
    int n;
} Heap;

void trocar(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void subir(Heap *h, int i)
{
    while (i > 0)
    {
        int pai = (i - 1) / 2;
        if (h->dados[pai] <= h->dados[i])
        {
            break;
        }
        trocar(&h->dados[pai], &h->dados[i]);
        i = pai;
    }
}

int heap_inserir(Heap *h, int valor)
{
    if (h->n == CAP)
    {
        return 0;
    }
    h->dados[h->n] = valor;
    subir(h, h->n);
    h->n++;
    return 1;
}

void descer(Heap *h, int i)
{
    for (;;)
    {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int menor = i;
        if (esq < h->n && h->dados[esq] < h->dados[menor])
        {
            menor = esq;
        }
        if (dir < h->n && h->dados[dir] < h->dados[menor])
        {
            menor = dir;
        }
        if (menor == i)
        {
            break;
        }
        trocar(&h->dados[i], &h->dados[menor]);
        i = menor;
    }
}

int heap_remover(Heap *h, int *saida)
{
    if (h->n == 0)
    {
        return 0;
    }
    *saida = h->dados[0];
    h->n--;
    h->dados[0] = h->dados[h->n];
    descer(h, 0);
    return 1;
}

void imprimir(const Heap *h)
{
    for (int i = 0; i < h->n; i++)
    {
        printf("%d ", h->dados[i]);
    }
    printf("\n");
}

int main(void)
{
    Heap h;
    h.n = 0;
    const int entrada[] = {50, 30, 70, 20, 10, 40};
    for (size_t i = 0; i < sizeof entrada / sizeof entrada[0]; i++)
    {
        heap_inserir(&h, entrada[i]);
        printf("insere %2d: ", entrada[i]);
        imprimir(&h);
    }
    int menor;
    printf("saem: ");
    while (heap_remover(&h, &menor))
    {
        printf("%d ", menor);
    }
    printf("\n");
    return 0;
}
