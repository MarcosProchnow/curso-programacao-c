#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "recursao.h"

int main(void)
{
    /* casos base */
    assert(potencia(5, 0) == 1);
    assert(potencia(0, 0) == 1);
    assert(potencia(7, 1) == 7);
    assert(potencia(0, 5) == 0);
    assert(potencia(1, 1000000) == 1);

    /* expoentes pares e impares */
    assert(potencia(2, 10) == 1024);
    assert(potencia(3, 5) == 243);
    assert(potencia(3, 4) == 81);
    assert(potencia(10, 9) == 1000000000LL);

    /* bases negativas */
    assert(potencia(-2, 3) == -8);
    assert(potencia(-2, 4) == 16);
    assert(potencia(-1, 4000000001u) == -1);
    assert(potencia(-1, 4000000000u) == 1);

    /* resultados grandes, no limite do long long */
    assert(potencia(2, 62) == 4611686018427387904LL);
    assert(potencia(3, 39) == 4052555153018976267LL);
    assert(potencia(-2, 63) == LLONG_MIN);

    /* expoente enorme: uma versao com expoente chamadas estoura a pilha */
    assert(potencia(1, 4000000000u) == 1);

    printf("Todos os testes de potencia passaram.\n");
    return 0;
}
