#include <stdio.h>
#include <string.h>

#define MAX 10

typedef enum
{
    ABERTO,
    FECHADO
} Situacao;

typedef struct
{
    int id;
    char titulo[41];
    Situacao situacao;
} Chamado;

Chamado criar(int id, const char titulo[])
{
    Chamado c;
    c.id = id;
    strcpy(c.titulo, titulo);
    c.situacao = ABERTO;
    return c;
}

void mostrar(Chamado c)
{
    printf("#%d %s [", c.id, c.titulo);
    if (c.situacao == ABERTO)
    {
        printf("aberto");
    }
    else
    {
        printf("fechado");
    }
    printf("]\n");
}

int adicionar(Chamado lista[], int n, Chamado novo)
{
    if (n >= MAX)
    {
        return n;
    }
    lista[n] = novo;
    return n + 1;
}

void listar(const Chamado lista[], int n)
{
    for (int i = 0; i < n; i++)
    {
        mostrar(lista[i]);
    }
}

int buscar(const Chamado lista[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (lista[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int fechar(Chamado lista[], int n, int id)
{
    int i = buscar(lista, n, id);
    if (i < 0)
    {
        return 0;
    }
    lista[i].situacao = FECHADO;
    return 1;
}

int main(void)
{
    Chamado lista[MAX];
    int n = 0;

    n = adicionar(lista, n, criar(1, "Impressora parada"));
    n = adicionar(lista, n, criar(2, "Sem internet"));
    n = adicionar(lista, n, criar(3, "Senha esquecida"));
    printf("%d chamados\n", n);
    listar(lista, n);

    int i = buscar(lista, n, 2);
    if (i >= 0)
    {
        printf("Achei: ");
        mostrar(lista[i]);
    }
    if (buscar(lista, n, 9) < 0)
    {
        printf("Chamado 9 nao existe\n");
    }

    fechar(lista, n, 2);
    printf("Depois de fechar o 2:\n");
    listar(lista, n);
    return 0;
}
