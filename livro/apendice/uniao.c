#include <stdio.h>

typedef struct {
    enum { INTEIRO, REAL } tipo;
    union {
        int i;
        double d;
    } valor;
} Numero;

void mostrar(Numero n) {
    if (n.tipo == INTEIRO) {
        printf("%d\n", n.valor.i);
    } else {
        printf("%.2f\n", n.valor.d);
    }
}

int main(void) {
    Numero a = {INTEIRO, {.i = 7}};
    Numero b = {REAL, {.d = 2.5}};
    mostrar(a);
    mostrar(b);
    return 0;
}
