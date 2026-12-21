#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "triagem.h"

#define ARQUIVO "triagem_teste.txt"

static Chamado chamado(int numero, int prioridade, const char *titulo)
{
    Chamado c = {numero, prioridade, ""};
    strncpy(c.titulo, titulo, TITULO_MAX - 1);
    return c;
}

static void escrever_arquivo(const char *texto)
{
    FILE *f = fopen(ARQUIVO, "w");
    assert(f != NULL);
    fputs(texto, f);
    fclose(f);
}

static void ler_arquivo(char *destino, size_t max)
{
    FILE *f = fopen(ARQUIVO, "r");
    assert(f != NULL);
    size_t n = fread(destino, 1, max - 1, f);
    destino[n] = '\0';
    fclose(f);
}

static void entrar_cinco(Triagem *t)
{
    Chamado c = chamado(10, 3, "Impressora parada");
    assert(triagem_entrar(t, &c));
    c = chamado(11, 1, "Servidor fora do ar");
    assert(triagem_entrar(t, &c));
    c = chamado(12, 2, "Senha esquecida");
    assert(triagem_entrar(t, &c));
    c = chamado(13, 1, "Rede lenta");
    assert(triagem_entrar(t, &c));
    c = chamado(14, 3, "Mouse quebrado");
    assert(triagem_entrar(t, &c));
}

int main(void)
{
    assert(triagem_criar(0) == NULL);
    triagem_liberar(NULL);

    /* regras de entrada */
    Triagem *t = triagem_criar(5);
    assert(t != NULL);
    Chamado saiu;
    assert(!triagem_proximo(t, &saiu));
    assert(!triagem_ver(t, &saiu));
    assert(triagem_tamanho(t) == 0);
    Chamado c = chamado(1, 0, "prioridade baixa demais");
    assert(!triagem_entrar(t, &c));
    c = chamado(1, 6, "prioridade alta demais");
    assert(!triagem_entrar(t, &c));
    c = chamado(1, 2, "");
    assert(!triagem_entrar(t, &c));
    c = chamado(1, 2, "com;ponto e virgula");
    assert(!triagem_entrar(t, &c));
    c = chamado(1, 2, "com\nquebra");
    assert(!triagem_entrar(t, &c));
    c = chamado(1, 2, "x");
    memset(c.titulo, 'a', TITULO_MAX); /* sem '\0' dentro do limite */
    assert(!triagem_entrar(t, &c));
    assert(triagem_tamanho(t) == 0);

    /* ordem: prioridade, e entrada nos empates */
    entrar_cinco(t);
    assert(triagem_tamanho(t) == 5);
    c = chamado(15, 1, "triagem cheia");
    assert(!triagem_entrar(t, &c));
    assert(triagem_tamanho(t) == 5);
    assert(triagem_ver(t, &saiu) && saiu.numero == 11);
    assert(triagem_tamanho(t) == 5);
    const int ordem[] = {11, 13, 12, 10, 14};
    for (int i = 0; i < 5; i++)
    {
        assert(triagem_proximo(t, &saiu));
        assert(saiu.numero == ordem[i]);
    }
    assert(strcmp(saiu.titulo, "Mouse quebrado") == 0 && saiu.prioridade == 3);
    assert(!triagem_proximo(t, &saiu));
    assert(triagem_tamanho(t) == 0);

    /* reuso depois de esvaziar: a ordem de entrada continua valendo */
    c = chamado(20, 2, "A");
    assert(triagem_entrar(t, &c));
    c = chamado(21, 2, "B");
    assert(triagem_entrar(t, &c));
    assert(triagem_proximo(t, &saiu) && saiu.numero == 20);
    c = chamado(22, 2, "C");
    assert(triagem_entrar(t, &c));
    assert(triagem_proximo(t, &saiu) && saiu.numero == 21);
    assert(triagem_proximo(t, &saiu) && saiu.numero == 22);
    triagem_liberar(t);

    /* muitos chamados */
    t = triagem_criar(1000);
    assert(t != NULL);
    for (int i = 0; i < 1000; i++)
    {
        c = chamado(i, (i * 7) % 5 + 1, "carga");
        assert(triagem_entrar(t, &c));
    }
    int prioridade_anterior = 0;
    int numero_anterior = -1;
    for (int i = 0; i < 1000; i++)
    {
        assert(triagem_proximo(t, &saiu));
        assert(saiu.prioridade >= prioridade_anterior);
        if (saiu.prioridade == prioridade_anterior)
        {
            assert(saiu.numero > numero_anterior);
        }
        prioridade_anterior = saiu.prioridade;
        numero_anterior = saiu.numero;
    }
    triagem_liberar(t);

    /* salvar e carregar */
    t = triagem_criar(8);
    assert(t != NULL);
    entrar_cinco(t);
    assert(triagem_salvar(t, ARQUIVO));
    assert(triagem_tamanho(t) == 5);
    assert(triagem_ver(t, &saiu) && saiu.numero == 11);
    char texto[512];
    ler_arquivo(texto, sizeof texto);
    assert(strcmp(texto,
                  "11;1;Servidor fora do ar\n"
                  "13;1;Rede lenta\n"
                  "12;2;Senha esquecida\n"
                  "10;3;Impressora parada\n"
                  "14;3;Mouse quebrado\n") == 0);
    triagem_liberar(t);

    t = triagem_carregar(ARQUIVO, 8);
    assert(t != NULL && triagem_tamanho(t) == 5);
    for (int i = 0; i < 5; i++)
    {
        assert(triagem_proximo(t, &saiu) && saiu.numero == ordem[i]);
    }
    assert(strcmp(saiu.titulo, "Mouse quebrado") == 0);
    triagem_liberar(t);

    assert(triagem_carregar(ARQUIVO, 4) == NULL); /* 5 linhas nao cabem em 4 */
    assert(triagem_carregar(ARQUIVO, 0) == NULL);
    assert(triagem_carregar("pasta_que_nao_existe/arquivo.txt", 8) == NULL);
    t = triagem_criar(1);
    assert(t != NULL);
    assert(!triagem_salvar(t, "pasta_que_nao_existe/arquivo.txt"));
    triagem_liberar(t);

    escrever_arquivo("");
    t = triagem_carregar(ARQUIVO, 3);
    assert(t != NULL && triagem_tamanho(t) == 0);
    triagem_liberar(t);

    escrever_arquivo("7;2;ultima linha sem quebra");
    t = triagem_carregar(ARQUIVO, 3);
    assert(t != NULL && triagem_tamanho(t) == 1);
    assert(triagem_proximo(t, &saiu) && saiu.numero == 7 && strcmp(saiu.titulo, "ultima linha sem quebra") == 0);
    triagem_liberar(t);

    const char *ruins[] = {
        "1;9;prioridade invalida\n",
        "1;0;prioridade invalida\n",
        "abc;1;numero invalido\n",
        "1;1\n",
        "1;1;\n",
        "1;x;prioridade invalida\n",
        "1;1;a;b\n",
        "5;2;boa\n6;7;ruim\n",
        "5;2;boa\nlinha sem campos\n",
        "1;1;12345678901234567890123456789012345678901234567890\n",
    };
    for (size_t i = 0; i < sizeof ruins / sizeof ruins[0]; i++)
    {
        escrever_arquivo(ruins[i]);
        assert(triagem_carregar(ARQUIVO, 8) == NULL);
    }

    remove(ARQUIVO);
    printf("Todos os testes passaram.\n");
    return 0;
}
