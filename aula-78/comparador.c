#include <stdio.h>
#include <string.h>

typedef struct
{
    char nome[16];
    int nota;
} Aluno;

typedef int (*Comparador)(const Aluno *, const Aluno *);

int dobro(int x)
{
    return 2 * x;
}

int quadrado(int x)
{
    return x * x;
}

int aplicar(int (*f)(int), int x)
{
    return f(x);
}

int por_nome(const Aluno *a, const Aluno *b)
{
    return strcmp(a->nome, b->nome);
}

int por_nota(const Aluno *a, const Aluno *b)
{
    return b->nota - a->nota;
}

void ordenar(Aluno *v, int n, Comparador cmp)
{
    for (int i = 1; i < n; i++)
    {
        Aluno atual = v[i];
        int j = i - 1;
        while (j >= 0 && cmp(&v[j], &atual) > 0)
        {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = atual;
    }
}

void mostrar(const Aluno *v, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("  %-6s %d\n", v[i].nome, v[i].nota);
    }
}

int main(void)
{
    printf("dobro de 7: %d\n", aplicar(dobro, 7));
    printf("quadrado de 7: %d\n", aplicar(quadrado, 7));

    Aluno turma[4] = {{"Marta", 9}, {"Ana", 8}, {"Zeca", 7}, {"Bia", 10}};

    printf("por nome:\n");
    ordenar(turma, 4, por_nome);
    mostrar(turma, 4);

    printf("por nota, da maior para a menor:\n");
    ordenar(turma, 4, por_nota);
    mostrar(turma, 4);
    return 0;
}
