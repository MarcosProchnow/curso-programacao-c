#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "atendimento.h"

static Chamado chamado(int numero, int prioridade, const char *titulo)
{
    Chamado c = {numero, prioridade, ""};
    strncpy(c.titulo, titulo, TITULO_MAX - 1);
    return c;
}

typedef struct
{
    int numeros[64];
    size_t n;
} Lista;

static void anotar(const Chamado *c, void *contexto)
{
    Lista *l = contexto;
    l->numeros[l->n++] = c->numero;
}

static void entrar_cinco(Atendimento *a)
{
    Chamado c = chamado(10, 3, "Impressora parada");
    assert(atendimento_entrar(a, &c));
    c = chamado(11, 1, "Servidor fora do ar");
    assert(atendimento_entrar(a, &c));
    c = chamado(12, 2, "Senha esquecida");
    assert(atendimento_entrar(a, &c));
    c = chamado(13, 1, "Rede lenta");
    assert(atendimento_entrar(a, &c));
    c = chamado(14, 3, "Mouse quebrado");
    assert(atendimento_entrar(a, &c));
}

static void testar_vazio(void)
{
    atendimento_liberar(NULL);
    Atendimento *a = atendimento_criar();
    assert(a != NULL);
    Chamado c;
    assert(atendimento_esperando(a) == 0 && atendimento_atendidos(a) == 0);
    assert(!atendimento_proximo(a, &c));
    assert(!atendimento_ver(a, &c));
    Lista l = {{0}, 0};
    assert(atendimento_listar_espera(a, anotar, &l) && l.n == 0);
    atendimento_listar_historico(a, anotar, &l);
    assert(l.n == 0);
    atendimento_liberar(a);
}

static void testar_prioridade_e_empate(void)
{
    Atendimento *a = atendimento_criar();
    entrar_cinco(a);
    assert(atendimento_esperando(a) == 5);

    Chamado c;
    assert(atendimento_ver(a, &c) && c.numero == 11);
    assert(atendimento_esperando(a) == 5); /* ver nao tira */

    int esperado[] = {11, 13, 12, 10, 14}; /* 1 antes de 2 antes de 3; empates por ordem de entrada */
    for (size_t i = 0; i < 5; i++)
    {
        assert(atendimento_proximo(a, &c));
        assert(c.numero == esperado[i]);
    }
    assert(!atendimento_proximo(a, &c));
    assert(atendimento_atendidos(a) == 5);

    atendimento_liberar(a);
}

static void testar_reuso_depois_de_esvaziar(void)
{
    Atendimento *a = atendimento_criar();
    Chamado c = chamado(1, 2, "Primeiro");
    assert(atendimento_entrar(a, &c));
    assert(atendimento_proximo(a, &c));
    assert(atendimento_esperando(a) == 0);

    c = chamado(2, 4, "Segundo");
    assert(atendimento_entrar(a, &c));
    c = chamado(3, 4, "Terceiro");
    assert(atendimento_entrar(a, &c));
    c = chamado(4, 4, "Quarto");
    assert(atendimento_entrar(a, &c));
    assert(atendimento_proximo(a, &c) && c.numero == 2);
    assert(atendimento_proximo(a, &c) && c.numero == 3);
    assert(atendimento_proximo(a, &c) && c.numero == 4);

    atendimento_liberar(a);
}

static void testar_recusas(void)
{
    Atendimento *a = atendimento_criar();
    Chamado ruim = chamado(1, 0, "Prioridade zero");
    assert(!atendimento_entrar(a, &ruim));
    ruim = chamado(1, PRIORIDADE_MAX + 1, "Prioridade alta demais");
    assert(!atendimento_entrar(a, &ruim));
    ruim = chamado(1, 2, "");
    assert(!atendimento_entrar(a, &ruim));
    ruim = chamado(1, 2, "Com;ponto e virgula");
    assert(!atendimento_entrar(a, &ruim));
    ruim = chamado(0, 2, "Numero zero");
    assert(!atendimento_entrar(a, &ruim));
    assert(!atendimento_entrar(a, NULL));
    assert(!atendimento_entrar(NULL, &ruim));
    assert(atendimento_esperando(a) == 0);

    Chamado c;
    assert(!atendimento_proximo(NULL, &c));
    assert(!atendimento_ver(NULL, &c));
    assert(atendimento_esperando(NULL) == 0 && atendimento_atendidos(NULL) == 0);
    atendimento_liberar(a);
}

static void testar_historico_e_lista_de_espera(void)
{
    Atendimento *a = atendimento_criar();
    entrar_cinco(a);

    Lista espera = {{0}, 0};
    assert(atendimento_listar_espera(a, anotar, &espera));
    int ordem_espera[] = {11, 13, 12, 10, 14};
    assert(espera.n == 5);
    for (size_t i = 0; i < 5; i++)
    {
        assert(espera.numeros[i] == ordem_espera[i]);
    }
    assert(atendimento_esperando(a) == 5); /* listar nao muda a fila */

    assert(atendimento_proximo(a, NULL)); /* saida pode ser NULL */
    Chamado c;
    assert(atendimento_proximo(a, &c) && c.numero == 13);

    Lista hist = {{0}, 0};
    atendimento_listar_historico(a, anotar, &hist);
    assert(hist.n == 2 && hist.numeros[0] == 11 && hist.numeros[1] == 13);
    assert(atendimento_atendidos(a) == 2 && atendimento_esperando(a) == 3);

    Chamado novo = chamado(15, 1, "Chegou urgente");
    assert(atendimento_entrar(a, &novo));
    assert(atendimento_proximo(a, &c) && c.numero == 15);
    hist.n = 0;
    atendimento_listar_historico(a, anotar, &hist);
    assert(hist.n == 3 && hist.numeros[2] == 15);

    atendimento_liberar(a);
}

static void testar_muitos(void)
{
    Atendimento *a = atendimento_criar();
    for (int n = 1; n <= 2000; n++) /* passa de varios crescimentos do vetor */
    {
        Chamado c = chamado(n, 1 + (n * 7) % PRIORIDADE_MAX, "Chamado em massa");
        assert(atendimento_entrar(a, &c));
    }
    assert(atendimento_esperando(a) == 2000);

    Chamado anterior;
    assert(atendimento_proximo(a, &anterior));
    for (int i = 1; i < 2000; i++)
    {
        Chamado atual;
        assert(atendimento_proximo(a, &atual));
        assert(anterior.prioridade < atual.prioridade ||
               (anterior.prioridade == atual.prioridade && anterior.numero < atual.numero));
        anterior = atual;
    }
    assert(atendimento_esperando(a) == 0 && atendimento_atendidos(a) == 2000);
    atendimento_liberar(a);
}

int main(void)
{
    testar_vazio();
    testar_prioridade_e_empate();
    testar_reuso_depois_de_esvaziar();
    testar_recusas();
    testar_historico_e_lista_de_espera();
    testar_muitos();
    printf("Todos os testes passaram.\n");
    return 0;
}
