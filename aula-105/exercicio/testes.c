#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "sistema.h"

#define ARQUIVO "sistema_teste.txt"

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

static void abrir_cinco(Sistema *s)
{
    Chamado c = chamado(10, 3, "Impressora parada");
    assert(sistema_abrir(s, &c));
    c = chamado(11, 1, "Servidor fora do ar");
    assert(sistema_abrir(s, &c));
    c = chamado(12, 2, "Senha esquecida");
    assert(sistema_abrir(s, &c));
    c = chamado(13, 1, "Rede lenta");
    assert(sistema_abrir(s, &c));
    c = chamado(14, 3, "Mouse quebrado");
    assert(sistema_abrir(s, &c));
}

static void ler_erros(FILE *erros, char *destino, size_t max)
{
    rewind(erros);
    size_t n = fread(destino, 1, max - 1, erros);
    destino[n] = '\0';
}

static void testar_abrir_buscar_atender(void)
{
    sistema_liberar(NULL);
    Sistema *s = sistema_criar();
    assert(s != NULL);
    assert(sistema_esperando(s) == 0 && sistema_atendidos(s) == 0);
    Chamado c;
    assert(!sistema_atender(s, &c));

    abrir_cinco(s);
    assert(sistema_esperando(s) == 5);
    assert(sistema_buscar(s, 12) != NULL && strcmp(sistema_buscar(s, 12)->titulo, "Senha esquecida") == 0);
    assert(sistema_buscar(s, 99) == NULL);

    Chamado repetido = chamado(12, 1, "Mesmo numero");
    assert(!sistema_abrir(s, &repetido));
    Chamado ruim = chamado(20, 7, "Prioridade invalida");
    assert(!sistema_abrir(s, &ruim));
    assert(sistema_esperando(s) == 5 && sistema_buscar(s, 20) == NULL);
    assert(sistema_buscar(s, 12)->prioridade == 2);

    assert(sistema_atender(s, &c) && c.numero == 11);
    assert(sistema_atender(s, &c) && c.numero == 13);
    assert(sistema_esperando(s) == 3 && sistema_atendidos(s) == 2);
    assert(sistema_buscar(s, 11) != NULL); /* atendido continua no cadastro */

    Chamado reabre = chamado(11, 1, "Numero de chamado ja atendido");
    assert(!sistema_abrir(s, &reabre));

    Lista espera = {{0}, 0};
    Lista hist = {{0}, 0};
    assert(sistema_listar_espera(s, anotar, &espera));
    sistema_listar_historico(s, anotar, &hist);
    assert(espera.n == 3 && espera.numeros[0] == 12 && espera.numeros[1] == 10 && espera.numeros[2] == 14);
    assert(hist.n == 2 && hist.numeros[0] == 11 && hist.numeros[1] == 13);

    assert(!sistema_abrir(NULL, &c));
    assert(sistema_buscar(NULL, 1) == NULL && !sistema_atender(NULL, &c));
    sistema_liberar(s);
}

static void testar_salvar(void)
{
    Sistema *s = sistema_criar();
    abrir_cinco(s);
    Chamado c;
    assert(sistema_atender(s, &c) && sistema_atender(s, &c));

    assert(sistema_salvar(s, ARQUIVO));
    char texto[1024];
    ler_arquivo(texto, sizeof texto);
    assert(strcmp(texto,
                  "A;11;1;Servidor fora do ar\n"
                  "A;13;1;Rede lenta\n"
                  "E;12;2;Senha esquecida\n"
                  "E;10;3;Impressora parada\n"
                  "E;14;3;Mouse quebrado\n") == 0);
    assert(sistema_esperando(s) == 3 && sistema_atendidos(s) == 2); /* salvar nao muda o sistema */

    FILE *tmp = fopen(ARQUIVO ".tmp", "r"); /* o temporario nao fica para tras */
    assert(tmp == NULL);

    assert(!sistema_salvar(s, "pasta_que_nao_existe/sistema.txt"));
    assert(!sistema_salvar(NULL, ARQUIVO) && !sistema_salvar(s, NULL));
    ler_arquivo(texto, sizeof texto); /* a falha nao estragou o arquivo anterior */
    assert(strncmp(texto, "A;11;1;", 7) == 0);

    sistema_liberar(s);
}

static void testar_recarregar_sem_perda(void)
{
    Sistema *s = sistema_criar();
    abrir_cinco(s);
    Chamado c;
    assert(sistema_atender(s, &c) && sistema_atender(s, &c));
    assert(sistema_salvar(s, ARQUIVO));

    Sistema *novo = sistema_criar();
    size_t ignoradas = 99;
    assert(sistema_carregar(novo, ARQUIVO, NULL, &ignoradas));
    assert(ignoradas == 0);
    assert(sistema_esperando(novo) == 3 && sistema_atendidos(novo) == 2);
    assert(sistema_buscar(novo, 11) != NULL && sistema_buscar(novo, 14) != NULL);

    Lista a = {{0}, 0};
    Lista b = {{0}, 0};
    sistema_listar_historico(novo, anotar, &a);
    assert(a.n == 2 && a.numeros[0] == 11 && a.numeros[1] == 13);
    a.n = 0;
    assert(sistema_listar_espera(novo, anotar, &a));
    assert(sistema_listar_espera(s, anotar, &b));
    assert(a.n == 3 && b.n == 3);
    for (size_t i = 0; i < 3; i++)
    {
        assert(a.numeros[i] == b.numeros[i]);
    }

    assert(sistema_atender(novo, &c) && c.numero == 12);
    assert(sistema_atender(novo, &c) && c.numero == 10); /* empate: o 10 entrou antes do 14 */
    assert(sistema_atender(novo, &c) && c.numero == 14);

    sistema_liberar(novo);
    sistema_liberar(s);
}

static void testar_arquivo_vazio_e_ausente(void)
{
    Sistema *s = sistema_criar();
    size_t ignoradas = 5;
    assert(!sistema_carregar(s, "arquivo_que_nao_existe.txt", NULL, &ignoradas));
    assert(ignoradas == 0);

    escrever_arquivo("");
    assert(sistema_carregar(s, ARQUIVO, NULL, &ignoradas));
    assert(ignoradas == 0 && sistema_esperando(s) == 0 && sistema_atendidos(s) == 0);
    assert(!sistema_carregar(NULL, ARQUIVO, NULL, NULL));
    sistema_liberar(s);
}

static void testar_sistema_nao_vazio(void)
{
    Sistema *s = sistema_criar();
    Chamado c = chamado(1, 2, "Ja existe");
    assert(sistema_abrir(s, &c));
    escrever_arquivo("E;5;1;Outro\n");
    assert(!sistema_carregar(s, ARQUIVO, NULL, NULL));
    assert(sistema_esperando(s) == 1 && sistema_buscar(s, 5) == NULL);
    sistema_liberar(s);
}

static void testar_linhas_invalidas(void)
{
    char longa[400];
    memset(longa, 'x', sizeof longa);
    memcpy(longa, "E;40;2;", 7);
    longa[sizeof longa - 1] = '\0';

    char texto[1024];
    snprintf(texto, sizeof texto,
             "A;1;1;Primeiro atendido\n"            /* 1 ok */
             "E;2;2\n"                              /* 2 campos faltando */
             "X;3;2;Situacao errada\n"              /* 3 situacao invalida */
             "E;abc;2;Numero ruim\n"                /* 4 numero invalido */
             "E;5;9;Prioridade ruim\n"              /* 5 prioridade invalida */
             "E;6;2;\n"                             /* 6 titulo invalido (vazio) */
             "E;7;2;Titulo;com;ponto e virgula\n"   /* 7 titulo invalido */
             "E;8;2;Segundo, em espera\n"           /* 8 ok */
             "E;8;1;Numero repetido\n"              /* 9 numero repetido */
             "\n"                                   /* 10 campos faltando */
             "A;9;1;Atendido depois de espera\n"    /* 11 fora de ordem */
             "%s\n"                                 /* 12 linha longa demais */
             "E;10;3;Ultimo, sem quebra de linha",   /* 13 ok, sem '\n' no fim */
             longa);
    escrever_arquivo(texto);

    Sistema *s = sistema_criar();
    FILE *erros = tmpfile();
    assert(erros != NULL);
    size_t ignoradas = 0;
    assert(sistema_carregar(s, ARQUIVO, erros, &ignoradas));
    assert(ignoradas == 10);
    assert(sistema_atendidos(s) == 1 && sistema_esperando(s) == 2);
    assert(sistema_buscar(s, 1) != NULL && sistema_buscar(s, 8) != NULL && sistema_buscar(s, 10) != NULL);
    assert(sistema_buscar(s, 8)->prioridade == 2); /* ficou o primeiro, nao o repetido */
    assert(sistema_buscar(s, 40) == NULL && sistema_buscar(s, 9) == NULL);

    char saida[1024];
    ler_erros(erros, saida, sizeof saida);
    assert(strstr(saida, "linha 2 ignorada: campos faltando\n") != NULL);
    assert(strstr(saida, "linha 3 ignorada: situacao invalida\n") != NULL);
    assert(strstr(saida, "linha 4 ignorada: numero invalido\n") != NULL);
    assert(strstr(saida, "linha 5 ignorada: prioridade invalida\n") != NULL);
    assert(strstr(saida, "linha 6 ignorada: titulo invalido\n") != NULL);
    assert(strstr(saida, "linha 7 ignorada: titulo invalido\n") != NULL);
    assert(strstr(saida, "linha 9 ignorada: numero repetido\n") != NULL);
    assert(strstr(saida, "linha 10 ignorada: campos faltando\n") != NULL);
    assert(strstr(saida, "linha 11 ignorada: atendido depois de espera\n") != NULL);
    assert(strstr(saida, "linha 12 ignorada: linha longa demais\n") != NULL);
    assert(strstr(saida, "linha 1 ") == NULL && strstr(saida, "linha 8 ") == NULL && strstr(saida, "linha 13 ") == NULL);
    fclose(erros);

    Chamado c;
    assert(sistema_atender(s, &c) && c.numero == 8);  /* prioridade 2 */
    assert(sistema_atender(s, &c) && c.numero == 10); /* prioridade 3 */
    sistema_liberar(s);
}

int main(void)
{
    testar_abrir_buscar_atender();
    testar_salvar();
    testar_recarregar_sem_perda();
    testar_arquivo_vazio_e_ausente();
    testar_sistema_nao_vazio();
    testar_linhas_invalidas();
    remove(ARQUIVO);
    printf("Todos os testes passaram.\n");
    return 0;
}
