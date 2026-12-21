#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ranking.h"

static void gravar(const char *caminho, const char *texto)
{
    FILE *f = fopen(caminho, "w");
    assert(f != NULL);
    fputs(texto, f);
    fclose(f);
}

int main(void)
{
    Jogador v[8];
    size_t n = 99;

    /* leitura normal, com acentos e sem o ultimo \n */
    gravar("t_ok.txt", "Marta;120\nJo\xc3\xa3o;90\nAna;120\nBia;90\nZeca;-5\nLuis;90");
    assert(ranking_carregar("t_ok.txt", v, 8, &n));
    assert(n == 6);
    assert(strcmp(v[0].nome, "Marta") == 0 && v[0].pontos == 120);
    assert(strcmp(v[1].nome, "Jo\xc3\xa3o") == 0 && v[1].pontos == 90);
    assert(v[4].pontos == -5);

    /* ordem: pontos decrescentes; empate, ordem alfabetica do nome */
    ranking_ordenar(v, n);
    assert(strcmp(v[0].nome, "Ana") == 0);
    assert(strcmp(v[1].nome, "Marta") == 0);
    assert(strcmp(v[2].nome, "Bia") == 0);
    assert(strcmp(v[3].nome, "Jo\xc3\xa3o") == 0);
    assert(strcmp(v[4].nome, "Luis") == 0);
    assert(strcmp(v[5].nome, "Zeca") == 0);
    assert(v[0].pontos >= v[1].pontos && v[4].pontos >= v[5].pontos);

    /* posicao: empatados dividem (120, 120, 90, 90, 90, -5 -> 1, 1, 3, 3, 3, 6) */
    assert(ranking_posicao(v, n, "Ana") == 1);
    assert(ranking_posicao(v, n, "Marta") == 1);
    assert(ranking_posicao(v, n, "Bia") == 3);
    assert(ranking_posicao(v, n, "Luis") == 3);
    assert(ranking_posicao(v, n, "Zeca") == 6);
    assert(ranking_posicao(v, n, "Ninguem") == 0);
    assert(ranking_posicao(v, 0, "Ana") == 0);

    /* um unico jogador, e vetor ja ordenado */
    ranking_ordenar(v, 1);
    ranking_ordenar(v, n);
    assert(strcmp(v[0].nome, "Ana") == 0);

    /* arquivo vazio: sucesso, zero jogadores */
    gravar("t_vazio.txt", "");
    n = 99;
    assert(ranking_carregar("t_vazio.txt", v, 8, &n) && n == 0);

    /* falhas: *n vale 0 */
    n = 99;
    assert(!ranking_carregar("t_nao_existe.txt", v, 8, &n) && n == 0);

    const char *ruins[] = {"Ana;10\nsem-ponto-e-virgula\n", "Ana;10\n;5\n", "Ana;dez\n",
                           "Ana;10x\n", "Ana;\n", "Ana;10\n\n", "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA;3\n"};
    for (size_t i = 0; i < sizeof ruins / sizeof ruins[0]; i++)
    {
        gravar("t_ruim.txt", ruins[i]);
        n = 99;
        assert(!ranking_carregar("t_ruim.txt", v, 8, &n) && n == 0);
    }

    /* mais jogadores que o maximo */
    gravar("t_muitos.txt", "a;1\nb;2\nc;3\n");
    n = 99;
    assert(!ranking_carregar("t_muitos.txt", v, 2, &n) && n == 0);
    assert(ranking_carregar("t_muitos.txt", v, 3, &n) && n == 3);

    remove("t_ok.txt");
    remove("t_vazio.txt");
    remove("t_ruim.txt");
    remove("t_muitos.txt");
    printf("Todos os testes passaram.\n");
    return 0;
}
