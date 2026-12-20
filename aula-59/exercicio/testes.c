#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "estoque.h"

#define TESTE "teste-estoque.dat"

static Produto fazer(int codigo, const char nome[], int quantidade, double preco)
{
    Produto p;
    p.codigo = codigo;
    strcpy(p.nome, nome);
    p.quantidade = quantidade;
    p.preco = preco;
    return p;
}

int main(void)
{
    Produto lista[MAX_PRODUTOS];
    int n = 0;

    n = cadastrar(lista, n, fazer(1, "Caneta", 10, 2.50));
    n = cadastrar(lista, n, fazer(2, "Caderno", 5, 12.00));
    assert(n == 2);
    assert(cadastrar(lista, n, fazer(1, "Outra", 1, 1.0)) == 2);
    assert(cadastrar(lista, n, fazer(3, "Lapis", -1, 1.0)) == 2);
    assert(cadastrar(lista, n, fazer(3, "Lapis", 1, -1.0)) == 2);
    assert(cadastrar(lista, n, fazer(3, "", 1, 1.0)) == 2);

    assert(entrada(lista, n, 1, 5) == 1);
    assert(lista[0].quantidade == 15);
    assert(entrada(lista, n, 1, 0) == 0);
    assert(entrada(lista, n, 1, -3) == 0);
    assert(entrada(lista, n, 9, 1) == 0);
    assert(lista[0].quantidade == 15);

    assert(saida(lista, n, 2, 5) == 1);
    assert(lista[1].quantidade == 0);
    assert(saida(lista, n, 2, 1) == 0);
    assert(saida(lista, n, 1, 16) == 0);
    assert(saida(lista, n, 1, -1) == 0);
    assert(saida(lista, n, 9, 1) == 0);
    assert(lista[0].quantidade == 15);

    assert(fabs(valor_total(lista, n) - 37.50) < 0.001);
    assert(fabs(valor_total(lista, 0)) < 0.001);

    Produto cheia[MAX_PRODUTOS];
    int m = 0;
    for (int i = 0; i < MAX_PRODUTOS; i++)
    {
        m = cadastrar(cheia, m, fazer(i, "X", 1, 1.0));
    }
    assert(m == MAX_PRODUTOS);
    assert(cadastrar(cheia, m, fazer(1000, "Y", 1, 1.0)) == MAX_PRODUTOS);

    remove(TESTE);
    Produto lido[MAX_PRODUTOS];
    assert(carregar_estoque(TESTE, lido, MAX_PRODUTOS) == 0);
    assert(salvar_estoque(TESTE, lista, n) == 1);
    assert(carregar_estoque(TESTE, lido, MAX_PRODUTOS) == 2);
    assert(lido[0].codigo == 1);
    assert(strcmp(lido[0].nome, "Caneta") == 0);
    assert(lido[0].quantidade == 15);
    assert(fabs(lido[1].preco - 12.0) < 0.001);
    assert(carregar_estoque(TESTE, lido, 1) == 1);
    assert(salvar_estoque("pasta-que-nao-existe/estoque.dat", lista, n) == 0);

    remove(TESTE);
    printf("ok\n");
    return 0;
}
