#include <stddef.h>

#include "recursao.h"

long long potencia(long long base, unsigned expoente) {
    if (expoente == 0) {
        return 1;
    }
    long long meio = potencia(base, expoente / 2);
    if (expoente % 2 == 1) {
        return meio * meio * base;
    }
    return meio * meio;
}

unsigned long hanoi(unsigned discos, char origem,
                    char destino, char auxiliar,
                    Movimento mover) {
    if (discos == 0) {
        return 0;
    }
    /* 1. tira de cima do maior todos os outros */
    unsigned long total =
        hanoi(discos - 1, origem, auxiliar, destino, mover);

    /* 2. leva o maior ao destino */
    if (mover != NULL) {
        mover(discos, origem, destino);
    }
    total++;

    /* 3. põe os outros em cima dele */
    total +=
        hanoi(discos - 1, auxiliar, destino, origem, mover);
    return total;
}
