#include <stdio.h>

int proximo_numero(void) {
    static int contador = 0;
    contador++;
    return contador;
}

int main(void) {
    printf("%d\n", proximo_numero());
    printf("%d\n", proximo_numero());
    printf("%d\n", proximo_numero());
    return 0;
}
