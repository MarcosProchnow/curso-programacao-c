#include <stdio.h>

#define LER      (1u << 0)
#define ESCREVER (1u << 1)
#define EXECUTAR (1u << 2)

static void mostrar(unsigned p) {
    printf("valor %u:%s%s%s\n", p,
           (p & LER) ? " ler" : "",
           (p & ESCREVER) ? " escrever" : "",
           (p & EXECUTAR) ? " executar" : "");
}

int main(void) {
    unsigned p = LER | ESCREVER;
    mostrar(p);
    p |= EXECUTAR;
    mostrar(p);
    p &= ~ESCREVER;
    mostrar(p);
    p ^= LER;
    mostrar(p);
    return 0;
}
