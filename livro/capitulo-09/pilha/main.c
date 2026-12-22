#include <stdio.h>
#include "pilha.h"

int main(void) {
    Pilha *p = pilha_criar();
    if (p == NULL) {
        return 1;
    }
    for (int i = 1; i <= 5; i++) {
        if (!pilha_empilhar(p, i * 10)) {
            pilha_destruir(p);
            return 1;
        }
    }
    int valor;
    while (pilha_desempilhar(p, &valor)) {
        printf("%d ", valor);
    }
    printf("\n");
    pilha_destruir(p);
    return 0;
}
