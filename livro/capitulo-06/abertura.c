#include <stdio.h>

struct Hora {
    int h, min;
};

struct Chamado {
    int numero;
    struct Hora abertura;
    int prioridade;
};

int main(void) {
    struct Chamado c = {
        .numero = 7, .abertura = {.h = 9, .min = 5}
    };

    printf("#%d aberto às %02d:%02d\n",
           c.numero, c.abertura.h, c.abertura.min);
    printf("prioridade: %d\n", c.prioridade);
    return 0;
}
