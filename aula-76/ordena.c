#include <stdio.h>

void trocar(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selecao(int *v, int n, int *trocas)
{
    *trocas = 0;
    for (int i = 0; i < n - 1; i++)
    {
        int menor = i;
        for (int j = i + 1; j < n; j++)
        {
            if (v[j] < v[menor])
            {
                menor = j;
            }
        }
        if (menor != i)
        {
            trocar(&v[i], &v[menor]);
            (*trocas)++;
        }
    }
}

void mostrar(const char *titulo, const int *v, int n, int custo)
{
    printf("%-12s", titulo);
    for (int i = 0; i < n; i++)
    {
        printf(" %d", v[i]);
    }
    printf("   (%d)\n", custo);
}

void insercao(int *v, int n, int *movimentos)
{
    *movimentos = 0;
    for (int i = 1; i < n; i++)
    {
        int atual = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > atual)
        {
            v[j + 1] = v[j];
            (*movimentos)++;
            j--;
        }
        v[j + 1] = atual;
    }
}

int main(void)
{
    int a[8] = {5, 2, 9, 1, 7, 3, 8, 4};
    int c;

    selecao(a, 8, &c);
    mostrar("selecao", a, 8, c);
    int b[8] = {5, 2, 9, 1, 7, 3, 8, 4};
    insercao(b, 8, &c);
    mostrar("insercao", b, 8, c);

    int ordenado[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    insercao(ordenado, 8, &c);
    mostrar("ja ordenado", ordenado, 8, c);

    int invertido[8] = {8, 7, 6, 5, 4, 3, 2, 1};
    insercao(invertido, 8, &c);
    mostrar("invertido", invertido, 8, c);
    return 0;
}
