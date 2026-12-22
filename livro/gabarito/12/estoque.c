#include <limits.h>
#include <stdio.h>

#include "estoque.h"

/* Devolve o índice, ou -1. Função só deste arquivo. */
static int procurar(const Produto lista[], int n,
                    int codigo) {
    for (int i = 0; i < n; i++) {
        if (lista[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* Devolve a nova quantidade, ou n se recusar o produto. */
int cadastrar(Produto lista[], int n, Produto novo) {
    if (n >= MAX_PRODUTOS || novo.nome[0] == '\0' ||
        novo.quantidade < 0 || novo.preco < 0.0) {
        return n;
    }
    if (procurar(lista, n, novo.codigo) >= 0) {
        return n;
    }
    lista[n] = novo;
    return n + 1;
}

/* entrada e saida devolvem 1 se deu certo e 0 se não. */
int entrada(Produto lista[], int n, int codigo, int qtd) {
    int i = procurar(lista, n, codigo);
    if (i < 0 || qtd <= 0) {
        return 0;
    }
    if (qtd > INT_MAX - lista[i].quantidade) {
        return 0; /* a soma não cabe em um int */
    }
    lista[i].quantidade += qtd;
    return 1;
}

int saida(Produto lista[], int n, int codigo, int qtd) {
    int i = procurar(lista, n, codigo);
    if (i < 0 || qtd <= 0 || qtd > lista[i].quantidade) {
        return 0;
    }
    lista[i].quantidade -= qtd;
    return 1;
}

double valor_total(const Produto lista[], int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += lista[i].quantidade * lista[i].preco;
    }
    return total;
}

int salvar_estoque(const char caminho[],
                   const Produto lista[], int n) {
    FILE *arq = fopen(caminho, "wb");
    if (arq == NULL) {
        return 0;
    }
    size_t escritos =
        fwrite(lista, sizeof(Produto), (size_t)n, arq);
    if (fclose(arq) != 0) {
        return 0;
    }
    return escritos == (size_t)n;
}

int carregar_estoque(const char caminho[], Produto lista[],
                     int max) {
    FILE *arq = fopen(caminho, "rb");
    if (arq == NULL) {
        return 0;
    }
    size_t lidos =
        fread(lista, sizeof(Produto), (size_t)max, arq);
    fclose(arq);
    return (int)lidos;
}
