/* Testes de integração: usam o sistema inteiro, como o
 * programa usa.
 * 1. Um dia de trabalho, com reinício no meio.
 * 2. Um arquivo danificado à mão entre duas execuções.
 * 3. Salvar e carregar de novo não muda o arquivo. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "sistema.h"

#define ARQ1 "integracao_dia.txt"
#define ARQ2 "integracao_copia.txt"

static Chamado chamado(int numero, int prioridade,
                       const char *titulo) {
    Chamado c = {numero, prioridade, ""};
    strncpy(c.titulo, titulo, TITULO_MAX - 1);
    return c;
}

static void abrir(Sistema *s, int numero, int prioridade,
                  const char *titulo) {
    Chamado c = chamado(numero, prioridade, titulo);
    assert(sistema_abrir(s, &c));
}

static void ler(const char *caminho, char *destino,
                size_t max) {
    FILE *f = fopen(caminho, "r");
    assert(f != NULL);
    size_t n = fread(destino, 1, max - 1, f);
    destino[n] = '\0';
    fclose(f);
}

/* Atende nos dois sistemas e confere se saem os mesmos. */
static void atender_igual(Sistema *a, Sistema *b,
                          size_t quantos) {
    for (size_t i = 0; i < quantos; i++) {
        Chamado x;
        Chamado y;
        bool ax = sistema_atender(a, &x);
        bool by = sistema_atender(b, &y);
        assert(ax == by);
        if (ax) {
            assert(x.numero == y.numero &&
                   x.prioridade == y.prioridade &&
                   strcmp(x.titulo, y.titulo) == 0);
        }
    }
}

static void cenario_dia_com_reinicio(void) {
    Sistema *original = sistema_criar();
    assert(original != NULL);
    for (int n = 1; n <= 12; n++) {
        abrir(original, n, 1 + (n * 5) % PRIORIDADE_MAX,
              "Chamado do dia");
    }
    Chamado c;
    for (int i = 0; i < 4; i++) {
        assert(sistema_atender(original, &c));
    }

    /* reinício: grava e carrega em um sistema novo */
    assert(sistema_salvar(original, ARQ1));
    Sistema *reiniciado = sistema_criar();
    assert(reiniciado != NULL);
    size_t ignoradas = 1;
    assert(
        sistema_carregar(reiniciado, ARQ1, NULL, &ignoradas));
    assert(ignoradas == 0);
    assert(sistema_esperando(reiniciado) ==
           sistema_esperando(original));
    assert(sistema_atendidos(reiniciado) ==
           sistema_atendidos(original));

    /* chegam outros, empatados com quem já esperava */
    for (int n = 13; n <= 16; n++) {
        abrir(original, n, 3, "Chegou depois do reinicio");
        abrir(reiniciado, n, 3, "Chegou depois do reinicio");
    }

    /* a ordem de atendimento é a mesma, até esvaziar */
    atender_igual(original, reiniciado, 40);
    assert(sistema_esperando(original) == 0 &&
           sistema_esperando(reiniciado) == 0);
    assert(sistema_atendidos(original) == 16 &&
           sistema_atendidos(reiniciado) == 16);

    sistema_liberar(original);
    sistema_liberar(reiniciado);
}

static void cenario_arquivo_danificado(void) {
    FILE *f = fopen(ARQ1, "w");
    assert(f != NULL);
    fputs("A;1;1;Atendido ontem\n"
          "E;2;2;Esperando\n"
          "E;3;\n"
          "E;4;1;Urgente\n"
          "lixo qualquer\n"
          "E;5;3;Ultimo\n",
          f);
    fclose(f);

    Sistema *s = sistema_criar();
    assert(s != NULL);
    FILE *erros = tmpfile();
    assert(erros != NULL);
    size_t ignoradas = 0;
    assert(sistema_carregar(s, ARQ1, erros, &ignoradas));
    assert(ignoradas == 2);
    assert(sistema_atendidos(s) == 1 &&
           sistema_esperando(s) == 3);

    char texto[256];
    rewind(erros);
    size_t n = fread(texto, 1, sizeof texto - 1, erros);
    texto[n] = '\0';
    assert(strstr(texto, "linha 3 ignorada") != NULL &&
           strstr(texto, "linha 5 ignorada") != NULL);
    fclose(erros);

    /* o sistema continua utilizável */
    abrir(s, 6, 1, "Aberto depois do carregamento");
    Chamado c;
    assert(sistema_atender(s, &c) && c.numero == 4);
    assert(sistema_atender(s, &c) && c.numero == 6);
    assert(sistema_atender(s, &c) && c.numero == 2);
    assert(sistema_atender(s, &c) && c.numero == 5);
    assert(!sistema_atender(s, &c));

    sistema_liberar(s);
}

static void cenario_salvar_e_carregar_de_novo(void) {
    Sistema *s = sistema_criar();
    assert(s != NULL);
    abrir(s, 1, 2, "Primeiro");
    abrir(s, 2, 1, "Segundo");
    abrir(s, 3, 2, "Terceiro");
    Chamado c;
    assert(sistema_atender(s, &c) && c.numero == 2);
    assert(sistema_salvar(s, ARQ1));

    Sistema *t = sistema_criar();
    assert(t != NULL);
    assert(sistema_carregar(t, ARQ1, NULL, NULL));
    assert(sistema_salvar(t, ARQ2));

    char a[512];
    char b[512];
    ler(ARQ1, a, sizeof a);
    ler(ARQ2, b, sizeof b);
    assert(strcmp(a, b) == 0);

    sistema_liberar(s);
    sistema_liberar(t);
}

int main(void) {
    cenario_dia_com_reinicio();
    cenario_arquivo_danificado();
    cenario_salvar_e_carregar_de_novo();
    remove(ARQ1);
    remove(ARQ2);
    printf("Todos os testes de integracao passaram.\n");
    return 0;
}
