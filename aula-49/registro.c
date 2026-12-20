#include <stdio.h>
#include <string.h>

struct Chamado
{
    int id;
    char titulo[41];
    int prioridade;
};

void mostrar(struct Chamado c)
{
    printf("#%d %s (prioridade %d)\n", c.id, c.titulo, c.prioridade);
}

struct Chamado criar(int id, const char titulo[], int prioridade)
{
    struct Chamado c;
    c.id = id;
    strcpy(c.titulo, titulo);
    c.prioridade = prioridade;
    return c;
}

int main(void)
{
    struct Chamado a;
    a.id = 1;
    strcpy(a.titulo, "Impressora parada");
    a.prioridade = 2;
    mostrar(a);

    struct Chamado b = {2, "Sem internet", 1};
    mostrar(b);

    struct Chamado c = criar(3, "Senha esquecida", 3);
    mostrar(c);

    struct Chamado copia = c;
    copia.prioridade = 1;
    mostrar(c);
    mostrar(copia);
    return 0;
}
