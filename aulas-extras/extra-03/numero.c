#include <stdio.h>

typedef enum { INTEIRO, REAL } Tipo;

typedef struct {
    Tipo tipo;
    union {
        long i;
        double d;
    } valor;
} Numero;

static void mostrar(Numero n) {
    if (n.tipo == INTEIRO) {
        printf("inteiro %ld\n", n.valor.i);
    } else {
        printf("real %.2f\n", n.valor.d);
    }
}

int main(void) {
    Numero a = {INTEIRO, {.i = 7}};
    Numero b = {REAL, {.d = 2.5}};
    mostrar(a);
    mostrar(b);
    printf("union: %zu bytes, struct: %zu bytes\n", sizeof a.valor, sizeof a);

    int x = 3, y = 9;
    int maior = x > y ? x : y;
    printf("maior: %d\n", maior);
    return 0;
}
