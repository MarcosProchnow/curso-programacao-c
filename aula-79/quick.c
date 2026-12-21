#include <stdio.h>
#include <stdlib.h>

#define N 2000

void quick(int *v, int inicio, int fim, long *comparacoes)
{
    if (inicio >= fim)
    {
        return;
    }
    int pivo = v[fim];
    int p = inicio;
    for (int i = inicio; i < fim; i++)
    {
        (*comparacoes)++;
        if (v[i] < pivo)
        {
            int temp = v[i];
            v[i] = v[p];
            v[p] = temp;
            p++;
        }
    }
    int temp = v[p];
    v[p] = v[fim];
    v[fim] = temp;
    quick(v, inicio, p - 1, comparacoes);
    quick(v, p + 1, fim, comparacoes);
}

typedef struct
{
    char nome[16];
    int nota;
} Aluno;

int por_nota(const void *a, const void *b)
{
    const Aluno *x = a;
    const Aluno *y = b;
    return (y->nota > x->nota) - (y->nota < x->nota);
}

int main(void)
{
    int v[8] = {5, 2, 9, 1, 7, 3, 8, 4};
    long c = 0;

    quick(v, 0, 7, &c);
    printf("quick:");
    for (int i = 0; i < 8; i++)
    {
        printf(" %d", v[i]);
    }
    printf("\n");

    int grande[N];
    for (int i = 0; i < N; i++)
    {
        grande[i] = i;
    }
    c = 0;
    quick(grande, 0, N - 1, &c);
    printf("ja ordenado, %d elementos: %ld comparacoes\n", N, c);

    srand(7);
    for (int i = 0; i < N; i++)
    {
        grande[i] = rand();
    }
    c = 0;
    quick(grande, 0, N - 1, &c);
    printf("embaralhado, %d elementos: %ld comparacoes\n", N, c);

    Aluno turma[4] = {{"Marta", 9}, {"Ana", 8}, {"Zeca", 7}, {"Bia", 10}};
    qsort(turma, 4, sizeof turma[0], por_nota);
    for (int i = 0; i < 4; i++)
    {
        printf("  %-6s %d\n", turma[i].nome, turma[i].nota);
    }
    return 0;
}
