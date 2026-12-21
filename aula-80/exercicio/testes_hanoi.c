#include <assert.h>
#include <stdio.h>

#include "recursao.h"

/* tres pinos simulados: cada um guarda a pilha de discos */
static unsigned pinos[3][32];
static unsigned altura[3];
static unsigned movimentos;

static int indice(char pino)
{
    assert(pino == 'A' || pino == 'B' || pino == 'C');
    return pino - 'A';
}

static void validar(unsigned disco, char origem, char destino)
{
    int o = indice(origem);
    int d = indice(destino);
    assert(o != d);
    assert(altura[o] > 0);
    assert(pinos[o][altura[o] - 1] == disco);              /* so se move o disco do topo */
    assert(altura[d] == 0 || pinos[d][altura[d] - 1] > disco); /* nunca um disco grande sobre um menor */
    altura[o]--;
    pinos[d][altura[d]++] = disco;
    movimentos++;
}

static void preparar(unsigned discos)
{
    altura[0] = altura[1] = altura[2] = 0;
    movimentos = 0;
    for (unsigned d = discos; d >= 1; d--)
    {
        pinos[0][altura[0]++] = d;
    }
}

int main(void)
{
    /* quantidade de movimentos: 2^n - 1 */
    assert(hanoi(0, 'A', 'C', 'B', NULL) == 0);
    assert(hanoi(1, 'A', 'C', 'B', NULL) == 1);
    assert(hanoi(2, 'A', 'C', 'B', NULL) == 3);
    assert(hanoi(10, 'A', 'C', 'B', NULL) == 1023);
    assert(hanoi(20, 'A', 'C', 'B', NULL) == 1048575);

    /* cada movimento e legal e, no fim, todos os discos estao no destino, na ordem */
    for (unsigned n = 1; n <= 10; n++)
    {
        preparar(n);
        unsigned long contados = hanoi(n, 'A', 'C', 'B', validar);
        assert(contados == movimentos);
        assert(movimentos == (1ul << n) - 1);
        assert(altura[0] == 0 && altura[1] == 0 && altura[2] == n);
        for (unsigned i = 0; i < n; i++)
        {
            assert(pinos[2][i] == n - i);
        }
    }

    /* outros nomes de pino */
    preparar(3);
    assert(hanoi(3, 'A', 'B', 'C', validar) == 7);
    assert(altura[1] == 3);

    printf("Todos os testes de hanoi passaram.\n");
    return 0;
}
