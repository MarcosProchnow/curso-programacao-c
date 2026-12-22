#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "cadastro.h"

static Chamado chamado(int numero, int prioridade, const char *titulo)
{
    Chamado c = {numero, prioridade, ""};
    strncpy(c.titulo, titulo, TITULO_MAX - 1);
    return c;
}

static void contar(const Chamado *c, void *contexto)
{
    (void)c;
    (*(size_t *)contexto)++;
}

static void somar_numeros(const Chamado *c, void *contexto)
{
    *(long *)contexto += c->numero;
}

static void testar_validacao(void)
{
    Chamado ok = chamado(1, 3, "Impressora parada");
    assert(chamado_valido(&ok));
    assert(!chamado_valido(NULL));

    Chamado c = chamado(0, 3, "Numero zero");
    assert(!chamado_valido(&c));
    c = chamado(-5, 3, "Numero negativo");
    assert(!chamado_valido(&c));
    c = chamado(1, 0, "Prioridade zero");
    assert(!chamado_valido(&c));
    c = chamado(1, PRIORIDADE_MAX + 1, "Prioridade alta demais");
    assert(!chamado_valido(&c));
    c = chamado(1, 3, "");
    assert(!chamado_valido(&c));
    c = chamado(1, 3, "Com;ponto e virgula");
    assert(!chamado_valido(&c));
    c = chamado(1, 3, "Com\nquebra");
    assert(!chamado_valido(&c));

    c = chamado(1, 3, "x");
    memset(c.titulo, 'a', TITULO_MAX); /* sem terminador */
    assert(!chamado_valido(&c));
    memset(c.titulo, 'a', TITULO_MAX - 1);
    c.titulo[TITULO_MAX - 1] = '\0'; /* o maior titulo possivel */
    assert(chamado_valido(&c));
}

static void testar_inserir_e_buscar(void)
{
    cadastro_liberar(NULL);

    Cadastro *cad = cadastro_criar();
    assert(cad != NULL);
    assert(cadastro_tamanho(cad) == 0);
    assert(cadastro_buscar(cad, 10) == NULL);

    Chamado a = chamado(10, 3, "Impressora parada");
    Chamado b = chamado(11, 1, "Servidor fora do ar");
    assert(cadastro_inserir(cad, &a));
    assert(cadastro_inserir(cad, &b));
    assert(cadastro_tamanho(cad) == 2);

    const Chamado *achado = cadastro_buscar(cad, 11);
    assert(achado != NULL);
    assert(achado->numero == 11 && achado->prioridade == 1);
    assert(strcmp(achado->titulo, "Servidor fora do ar") == 0);
    assert(achado != &b); /* guarda uma copia */

    strcpy(b.titulo, "Alterado fora");
    assert(strcmp(cadastro_buscar(cad, 11)->titulo, "Servidor fora do ar") == 0);
    assert(cadastro_buscar(cad, 12) == NULL);

    cadastro_liberar(cad);
}

static void testar_recusas(void)
{
    Cadastro *cad = cadastro_criar();
    Chamado a = chamado(10, 3, "Impressora parada");
    assert(cadastro_inserir(cad, &a));

    Chamado repetido = chamado(10, 1, "Outro chamado, mesmo numero");
    assert(!cadastro_inserir(cad, &repetido));
    assert(cadastro_tamanho(cad) == 1);
    assert(cadastro_buscar(cad, 10)->prioridade == 3); /* o original continua */

    Chamado ruim = chamado(11, 9, "Prioridade invalida");
    assert(!cadastro_inserir(cad, &ruim));
    ruim = chamado(0, 2, "Numero invalido");
    assert(!cadastro_inserir(cad, &ruim));
    ruim = chamado(12, 2, "Com;ponto e virgula");
    assert(!cadastro_inserir(cad, &ruim));
    assert(!cadastro_inserir(cad, NULL));
    assert(!cadastro_inserir(NULL, &a));
    assert(cadastro_tamanho(cad) == 1);
    assert(cadastro_buscar(cad, 11) == NULL);
    assert(cadastro_buscar(cad, 12) == NULL);
    assert(cadastro_buscar(NULL, 10) == NULL);

    cadastro_liberar(cad);
}

static void testar_remover(void)
{
    Cadastro *cad = cadastro_criar();
    assert(!cadastro_remover(cad, 1));
    for (int n = 1; n <= 5; n++)
    {
        Chamado c = chamado(n, 2, "Chamado");
        assert(cadastro_inserir(cad, &c));
    }
    assert(cadastro_remover(cad, 3));
    assert(!cadastro_remover(cad, 3));
    assert(cadastro_buscar(cad, 3) == NULL);
    assert(cadastro_tamanho(cad) == 4);
    assert(cadastro_buscar(cad, 2) != NULL && cadastro_buscar(cad, 4) != NULL);

    Chamado de_novo = chamado(3, 1, "Reaberto");
    assert(cadastro_inserir(cad, &de_novo)); /* o numero liberado pode voltar */
    assert(cadastro_buscar(cad, 3)->prioridade == 1);
    assert(!cadastro_remover(NULL, 1));

    cadastro_liberar(cad);
}

static void testar_muitos_chamados(void)
{
    Cadastro *cad = cadastro_criar();
    for (int n = 1; n <= 5000; n++) /* bem mais que os baldes: forca colisoes */
    {
        Chamado c = chamado(n, 1 + n % PRIORIDADE_MAX, "Chamado em massa");
        assert(cadastro_inserir(cad, &c));
    }
    assert(cadastro_tamanho(cad) == 5000);
    for (int n = 1; n <= 5000; n++)
    {
        const Chamado *c = cadastro_buscar(cad, n);
        assert(c != NULL && c->numero == n);
    }
    assert(cadastro_buscar(cad, 5001) == NULL);

    for (int n = 2; n <= 5000; n += 2)
    {
        assert(cadastro_remover(cad, n));
    }
    assert(cadastro_tamanho(cad) == 2500);
    for (int n = 1; n <= 5000; n++)
    {
        assert((cadastro_buscar(cad, n) != NULL) == (n % 2 == 1));
    }

    cadastro_liberar(cad);
}

static void testar_percorrer(void)
{
    Cadastro *cad = cadastro_criar();
    size_t visitados = 7;
    cadastro_percorrer(cad, contar, &visitados);
    assert(visitados == 7); /* sem chamados, nada e visitado */
    visitados = 0;
    cadastro_percorrer(cad, contar, &visitados);
    assert(visitados == 0);

    for (int n = 1; n <= 100; n++)
    {
        Chamado c = chamado(n, 2, "Chamado");
        assert(cadastro_inserir(cad, &c));
    }
    visitados = 0;
    long soma = 0;
    cadastro_percorrer(cad, contar, &visitados);
    cadastro_percorrer(cad, somar_numeros, &soma);
    assert(visitados == 100);
    assert(soma == 5050); /* cada chamado foi visitado uma vez */
    cadastro_percorrer(NULL, contar, &visitados);
    cadastro_percorrer(cad, NULL, &visitados);

    cadastro_liberar(cad);
}

int main(void)
{
    testar_validacao();
    testar_inserir_e_buscar();
    testar_recusas();
    testar_remover();
    testar_muitos_chamados();
    testar_percorrer();
    printf("Todos os testes passaram.\n");
    return 0;
}
