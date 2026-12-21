#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "vetor.h"

int main(void)
{
    Vetor v;
    int x = -1;

    /* vazio */
    vetor_iniciar(&v);
    assert(v.tamanho == 0 && v.capacidade == 0 && v.dados == NULL);
    assert(!vetor_obter(&v, 0, &x) && x == -1);

    /* crescimento, preservando os valores */
    for (int i = 0; i < 1000; i++) {
        assert(vetor_adicionar(&v, i * 2));
    }
    assert(v.tamanho == 1000 && v.capacidade >= 1000);
    for (int i = 0; i < 1000; i++) {
        assert(vetor_obter(&v, (size_t)i, &x) && x == i * 2);
    }

    /* índice inválido */
    assert(!vetor_obter(&v, 1000, &x));
    assert(!vetor_alterar(&v, 1000, 5));
    assert(vetor_alterar(&v, 10, 7));
    assert(vetor_obter(&v, 10, &x) && x == 7);

    vetor_liberar(&v);
    assert(v.tamanho == 0 && v.dados == NULL);
    assert(vetor_adicionar(&v, 1));
    vetor_liberar(&v);

    /* capacidade grande demais: recusa e não mexe no vetor */
    Vetor cheio = {NULL, SIZE_MAX / 4, SIZE_MAX / 4};
    assert(!vetor_adicionar(&cheio, 1));
    assert(cheio.dados == NULL && cheio.capacidade == SIZE_MAX / 4);

    printf("Todos os testes passaram.\n");
    return 0;
}
