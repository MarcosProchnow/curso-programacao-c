#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "arquivo.h"

char *carregar_arquivo(const char *caminho, size_t *tamanho) {
    *tamanho = 0;

    FILE *arq = fopen(caminho, "rb");
    if (arq == NULL) {
        return NULL;
    }

    size_t capacidade = 16;
    size_t usados = 0;
    size_t lidos;
    char *dados = malloc(capacidade);
    bool ok = dados != NULL;

    /* o - 1 guarda um lugar para o '\0' */
    while (ok && (lidos = fread(dados + usados, 1,
                                capacidade - 1 - usados,
                                arq)) > 0) {
        usados += lidos;
        if (usados < capacidade - 1) {
            break; /* veio menos que o pedido: acabou */
        }
        char *p = NULL;
        if (capacidade <= SIZE_MAX / 2) {
            p = realloc(dados, capacidade * 2);
        }
        if (p == NULL) {
            ok = false;
        } else {
            dados = p;
            capacidade *= 2;
        }
    }

    /* a leitura para no fim do arquivo e também em erro */
    if (ferror(arq)) {
        ok = false;
    }
    fclose(arq);
    if (!ok) {
        free(dados);
        return NULL;
    }

    dados[usados] = '\0';
    *tamanho = usados;
    return dados;
}
