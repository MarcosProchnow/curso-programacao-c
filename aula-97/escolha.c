#include <stdio.h>
#include <stdlib.h>

#define N 10000
#define BALDES 4096

long passos;
int busca_linear(const int *v, int n, int x)
{
    for (int i = 0; i < n; i++)
    {
        passos++;
        if (v[i] == x)
        {
            return i;
        }
    }
    return -1;
}

int busca_binaria(const int *v, int n, int x)
{
    int a = 0;
    int b = n - 1;
    while (a <= b)
    {
        int m = (a + b) / 2;
        passos++;
        if (v[m] == x)
        {
            return m;
        }
        if (v[m] < x)
        {
            a = m + 1;
        }
        else
        {
            b = m - 1;
        }
    }
    return -1;
}

typedef struct Arv
{
    int valor;
    struct Arv *esq;
    struct Arv *dir;
} Arv;

int arv_inserir(Arv **r, int v)
{
    if (*r == NULL)
    {
        *r = calloc(1, sizeof **r);
        if (*r == NULL)
        {
            return 0;
        }
        (*r)->valor = v;
        return 1;
    }
    return arv_inserir(v < (*r)->valor ? &(*r)->esq : &(*r)->dir, v);
}

int arv_buscar(const Arv *r, int x)
{
    while (r != NULL)
    {
        passos++;
        if (x == r->valor)
        {
            return 1;
        }
        r = x < r->valor ? r->esq : r->dir;
    }
    return 0;
}

void arv_liberar(Arv *r)
{
    if (r != NULL)
    {
        arv_liberar(r->esq);
        arv_liberar(r->dir);
        free(r);
    }
}

typedef struct Cel
{
    int valor;
    struct Cel *prox;
} Cel;

int hash_inserir(Cel **baldes, int v)
{
    Cel *c = malloc(sizeof *c);
    if (c == NULL)
    {
        return 0;
    }
    unsigned i = (unsigned)v % BALDES;
    c->valor = v;
    c->prox = baldes[i];
    baldes[i] = c;
    return 1;
}

int hash_buscar(Cel **baldes, int x)
{
    for (const Cel *p = baldes[(unsigned)x % BALDES]; p != NULL; p = p->prox)
    {
        passos++;
        if (p->valor == x)
        {
            return 1;
        }
    }
    return 0;
}

void hash_liberar(Cel **baldes)
{
    for (int i = 0; i < BALDES; i++)
    {
        while (baldes[i] != NULL)
        {
            Cel *prox = baldes[i]->prox;
            free(baldes[i]);
            baldes[i] = prox;
        }
    }
}

int main(void)
{
    static int desordenado[N];
    static int ordenado[N];
    static Cel *baldes[BALDES];
    Arv *raiz = NULL;
    for (int i = 0; i < N; i++)
    {
        ordenado[i] = i + 1;
        desordenado[i] = i + 1;
    }
    srand(1);
    for (int i = N - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int t = desordenado[i];
        desordenado[i] = desordenado[j];
        desordenado[j] = t;
    }
    for (int i = 0; i < N; i++)
    {
        if (!arv_inserir(&raiz, desordenado[i]) || !hash_inserir(baldes, desordenado[i]))
        {
            return 1;
        }
    }
    long linear = 0;
    long binaria = 0;
    long arvore = 0;
    long tabela = 0;
    for (int x = 1; x <= N; x++)
    {
        passos = 0;
        busca_linear(desordenado, N, x);
        linear += passos;
        passos = 0;
        busca_binaria(ordenado, N, x);
        binaria += passos;
        passos = 0;
        arv_buscar(raiz, x);
        arvore += passos;
        passos = 0;
        hash_buscar(baldes, x);
        tabela += passos;
    }
    printf("media de passos por busca, com %d chaves:\n", N);
    printf("  vetor desordenado: %.1f\n", (double)linear / N);
    printf("  vetor ordenado:    %.1f\n", (double)binaria / N);
    printf("  arvore de busca:   %.1f\n", (double)arvore / N);
    printf("  tabela hash:       %.1f\n", (double)tabela / N);
    arv_liberar(raiz);
    hash_liberar(baldes);
    return 0;
}
