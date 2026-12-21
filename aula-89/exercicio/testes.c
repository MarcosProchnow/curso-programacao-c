#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "atendimento.h"

static Cliente cliente(int senha, const char *nome, int chegada, int duracao)
{
    Cliente c = {senha, "", chegada, duracao};
    strncpy(c.nome, nome, NOME_MAX - 1);
    return c;
}

int main(void)
{
    assert(fila_criar(0) == NULL);

    Fila *f = fila_criar(3);
    assert(f != NULL);
    Cliente c = cliente(1, "Ana", 0, 5);
    Cliente saiu;
    assert(!fila_sair(f, &saiu));
    assert(fila_tamanho(f) == 0);
    assert(fila_entrar(f, &c));
    c = cliente(2, "Bia", 2, 3);
    assert(fila_entrar(f, &c));
    c = cliente(3, "Caio", 10, 4);
    assert(fila_entrar(f, &c));
    c = cliente(4, "Davi", 11, 1);
    assert(!fila_entrar(f, &c));
    assert(fila_tamanho(f) == 3);

    assert(fila_sair(f, &saiu));
    assert(saiu.senha == 1 && strcmp(saiu.nome, "Ana") == 0 && saiu.duracao == 5);
    assert(fila_entrar(f, &c));
    assert(fila_tamanho(f) == 3);
    assert(fila_sair(f, &saiu) && saiu.senha == 2);
    assert(fila_sair(f, &saiu) && saiu.senha == 3);
    assert(fila_sair(f, &saiu) && saiu.senha == 4);
    assert(!fila_sair(f, &saiu));
    assert(fila_tamanho(f) == 0);

    for (int rodada = 0; rodada < 10; rodada++)
    {
        for (int i = 0; i < 2; i++)
        {
            c = cliente(rodada * 2 + i, "X", 0, 1);
            assert(fila_entrar(f, &c));
        }
        assert(fila_sair(f, &saiu) && saiu.senha == rodada * 2);
        assert(fila_sair(f, &saiu) && saiu.senha == rodada * 2 + 1);
    }
    fila_liberar(f);

    f = fila_criar(8);
    assert(f != NULL);
    char texto[512];
    assert(atendimento_relatorio(f, texto, sizeof texto));
    assert(strcmp(texto, "Atendidos: 0, espera media: 0.0\n") == 0);

    c = cliente(1, "Ana", 0, 5);
    assert(fila_entrar(f, &c));
    c = cliente(2, "Bia", 2, 3);
    assert(fila_entrar(f, &c));
    c = cliente(3, "Caio", 10, 4);
    assert(fila_entrar(f, &c));
    const char *esperado =
        "Senha 1 Ana: chegou 0, atendida de 0 a 5, esperou 0\n"
        "Senha 2 Bia: chegou 2, atendida de 5 a 8, esperou 3\n"
        "Senha 3 Caio: chegou 10, atendida de 10 a 14, esperou 0\n"
        "Atendidos: 3, espera media: 1.0\n";
    assert(atendimento_relatorio(f, texto, sizeof texto));
    assert(strcmp(texto, esperado) == 0);
    assert(fila_tamanho(f) == 0);

    c = cliente(7, "Eva", 4, 2);
    assert(fila_entrar(f, &c));
    c = cliente(8, "Fabio", 4, 6);
    assert(fila_entrar(f, &c));
    assert(atendimento_relatorio(f, texto, sizeof texto));
    assert(strcmp(texto,
                  "Senha 7 Eva: chegou 4, atendida de 4 a 6, esperou 0\n"
                  "Senha 8 Fabio: chegou 4, atendida de 6 a 12, esperou 2\n"
                  "Atendidos: 2, espera media: 1.0\n") == 0);

    c = cliente(9, "Gil", 0, 1);
    assert(fila_entrar(f, &c));
    char pequeno[16 + 4];
    memset(pequeno, '#', sizeof pequeno);
    assert(!atendimento_relatorio(f, pequeno, 16));
    for (size_t i = 16; i < sizeof pequeno; i++)
    {
        assert(pequeno[i] == '#');
    }
    fila_liberar(f);

    fila_liberar(NULL);
    printf("Todos os testes passaram.\n");
    return 0;
}
