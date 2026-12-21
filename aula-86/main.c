#include <stdio.h>

#include "fila.h"

int main(void)
{
    Fila *f = fila_criar(4);
    if (f == NULL)
    {
        return 1;
    }
    for (int i = 1; i <= 5; i++)
    {
        printf("entrar %d: %s\n", i, fila_entrar(f, i) ? "ok" : "cheia");
    }
    fila_mostrar(f);
    int v;
    fila_sair(f, &v);
    fila_sair(f, &v);
    printf("saiu ate %d\n", v);
    fila_entrar(f, 6);
    fila_entrar(f, 7);
    fila_mostrar(f);
    while (fila_sair(f, &v))
    {
        printf("saiu %d\n", v);
    }
    printf("sair da vazia: %s\n", fila_sair(f, &v) ? "ok" : "vazia");
    fila_liberar(f);
    return 0;
}
