#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int valor;
    struct No *esq;
    struct No *dir;
} No;

int inserir(No **raiz, int valor)
{
    if (*raiz == NULL)
    {
        *raiz = calloc(1, sizeof **raiz);
        if (*raiz == NULL)
        {
            return 0;
        }
        (*raiz)->valor = valor;
        return 1;
    }
    if (valor < (*raiz)->valor)
    {
        return inserir(&(*raiz)->esq, valor);
    }
    if (valor > (*raiz)->valor)
    {
        return inserir(&(*raiz)->dir, valor);
    }
    return 0;
}

int buscar(const No *raiz, int valor)
{
    int passos = 0;
    while (raiz != NULL)
    {
        passos++;
        if (valor == raiz->valor)
        {
            break;
        }
        raiz = valor < raiz->valor ? raiz->esq : raiz->dir;
    }
    return passos;
}

int altura(const No *r)
{
    if (r == NULL)
    {
        return 0;
    }
    int e = altura(r->esq);
    int d = altura(r->dir);
    return 1 + (e > d ? e : d);
}

void liberar(No *r)
{
    if (r == NULL)
    {
        return;
    }
    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

void experimento(int n, int embaralhar)
{
    int *valores = malloc((size_t)n * sizeof *valores);
    if (valores == NULL)
    {
        return;
    }
    for (int i = 0; i < n; i++)
    {
        valores[i] = i + 1;
    }
    if (embaralhar)
    {
        for (int i = n - 1; i > 0; i--)
        {
            int j = rand() % (i + 1);
            int troca = valores[i];
            valores[i] = valores[j];
            valores[j] = troca;
        }
    }
    No *raiz = NULL;
    for (int i = 0; i < n; i++)
    {
        inserir(&raiz, valores[i]);
    }
    long total = 0;
    for (int v = 1; v <= n; v++)
    {
        total += buscar(raiz, v);
    }
    printf("%-11s n=%d altura=%d media de passos=%.1f\n", embaralhar ? "embaralhado" : "em ordem", n, altura(raiz), (double)total / n);
    liberar(raiz);
    free(valores);
}

int main(void)
{
    srand(42);
    experimento(1000, 0);
    experimento(1000, 1);
    experimento(5000, 0);
    experimento(5000, 1);
    return 0;
}
