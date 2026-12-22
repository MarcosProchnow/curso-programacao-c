#include <stdio.h>

struct Chamado {
    int numero;
    char titulo[40];
    int prioridade;
};

void mostrar(struct Chamado c) {
    printf("#%d %s (prioridade %d)\n",
           c.numero, c.titulo, c.prioridade);
}

int main(void) {
    struct Chamado a = {1, "Impressora parada", 2};
    struct Chamado b = a;

    b.numero = 2;
    b.prioridade = 1;
    mostrar(a);
    mostrar(b);
    return 0;
}
