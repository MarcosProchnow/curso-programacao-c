#include "sistema.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "atendimento.h"
#include "cadastro.h"

#define LINHA_MAX 255

struct Sistema {
    Cadastro *cad;
    Atendimento *atend;
};

Sistema *sistema_criar(void) {
    Sistema *s = malloc(sizeof(Sistema));
    if (s == NULL) {
        return NULL;
    }
    s->cad = cadastro_criar();
    s->atend = atendimento_criar();
    if (s->cad == NULL || s->atend == NULL) {
        cadastro_liberar(s->cad);
        atendimento_liberar(s->atend);
        free(s);
        return NULL;
    }
    return s;
}

void sistema_liberar(Sistema *s) {
    if (s == NULL) {
        return;
    }
    cadastro_liberar(s->cad);
    atendimento_liberar(s->atend);
    free(s);
}

bool sistema_abrir(Sistema *s, const Chamado *c) {
    if (s == NULL || !cadastro_inserir(s->cad, c)) {
        return false;
    }
    if (!atendimento_entrar(s->atend, c)) {
        /* desfaz: o chamado entra nos dois ou em nenhum */
        cadastro_remover(s->cad, c->numero);
        return false;
    }
    return true;
}

const Chamado *sistema_buscar(const Sistema *s, int numero) {
    return s == NULL ? NULL : cadastro_buscar(s->cad, numero);
}

bool sistema_atender(Sistema *s, Chamado *saida) {
    return s != NULL && atendimento_proximo(s->atend, saida);
}

size_t sistema_esperando(const Sistema *s) {
    return s == NULL ? 0 : atendimento_esperando(s->atend);
}

size_t sistema_atendidos(const Sistema *s) {
    return s == NULL ? 0 : atendimento_atendidos(s->atend);
}

bool sistema_listar_espera(const Sistema *s,
                           void (*visita)(const Chamado *c,
                                          void *contexto),
                           void *contexto) {
    return s != NULL && atendimento_listar_espera(
                            s->atend, visita, contexto);
}

void sistema_listar_historico(const Sistema *s,
                              void (*visita)(const Chamado *c,
                                             void *contexto),
                              void *contexto) {
    if (s != NULL) {
        atendimento_listar_historico(s->atend, visita,
                                     contexto);
    }
}

/* O contexto de gravar_linha. */
typedef struct {
    FILE *arquivo;
    char situacao;
    bool ok;
} Gravacao;

static void gravar_linha(const Chamado *c, void *contexto) {
    Gravacao *g = contexto;
    if (fprintf(g->arquivo, "%c;%d;%d;%s\n", g->situacao,
                c->numero, c->prioridade, c->titulo) < 0) {
        g->ok = false;
    }
}

bool sistema_salvar(const Sistema *s, const char *caminho) {
    if (s == NULL || caminho == NULL) {
        return false;
    }
    char temporario[1024];
    if (snprintf(temporario, sizeof temporario, "%s.tmp",
                 caminho) >= (int)sizeof temporario) {
        return false;
    }
    FILE *f = fopen(temporario, "w");
    if (f == NULL) {
        return false;
    }

    Gravacao g = {f, 'A', true};
    sistema_listar_historico(s, gravar_linha, &g);
    g.situacao = 'E';
    bool listou = sistema_listar_espera(s, gravar_linha, &g);

    bool fechou = fclose(f) == 0;
    if (!listou || !g.ok || !fechou ||
        rename(temporario, caminho) != 0) {
        remove(temporario);
        return false;
    }
    return true;
}

/* Interpreta uma linha já sem o '\n'. Devolve NULL se ela
 * estiver certa, ou o motivo de estar errada. */
static const char *interpretar(char *linha, char *situacao,
                               Chamado *c) {
    char *campos[4];
    size_t n = 0;
    char *p = linha;
    campos[n++] = p;
    while (n < 4) {
        char *sep = strchr(p, ';');
        if (sep == NULL) {
            break;
        }
        *sep = '\0';
        p = sep + 1;
        campos[n++] = p;
    }
    if (n < 4) {
        return "campos faltando";
    }

    if (strcmp(campos[0], "A") != 0 &&
        strcmp(campos[0], "E") != 0) {
        return "situacao invalida";
    }
    *situacao = campos[0][0];

    char *fim;
    errno = 0;
    long numero = strtol(campos[1], &fim, 10);
    if (campos[1][0] == '\0' || *fim != '\0' ||
        errno == ERANGE || numero <= 0 || numero > INT_MAX) {
        return "numero invalido";
    }
    long prioridade = strtol(campos[2], &fim, 10);
    if (campos[2][0] == '\0' || *fim != '\0' ||
        prioridade < 1 || prioridade > PRIORIDADE_MAX) {
        return "prioridade invalida";
    }
    if (strlen(campos[3]) >= TITULO_MAX) {
        return "titulo grande demais";
    }

    memset(c, 0, sizeof *c);
    c->numero = (int)numero;
    c->prioridade = (int)prioridade;
    strcpy(c->titulo, campos[3]);
    return chamado_valido(c) ? NULL : "titulo invalido";
}

/* Como fgets, mas também informa quantos bytes leu. Assim,
 * sistema_carregar percebe um '\0' no meio da linha. */
static bool ler_linha(FILE *f, char *linha, size_t max,
                      size_t *tam) {
    size_t n = 0;
    int ch;
    while (n < max - 1 && (ch = getc(f)) != EOF) {
        linha[n] = (char)ch;
        n++;
        if (ch == '\n') {
            break;
        }
    }
    linha[n] = '\0';
    *tam = n;
    return n > 0;
}

bool sistema_carregar(Sistema *s, const char *caminho,
                      FILE *erros, size_t *ignoradas) {
    if (ignoradas != NULL) {
        *ignoradas = 0;
    }
    if (s == NULL || caminho == NULL ||
        cadastro_tamanho(s->cad) != 0) {
        return false;
    }
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return false;
    }

    char linha[LINHA_MAX + 3]; /* mais "\r\n" e o '\0' */
    size_t tam = 0;
    size_t numero_linha = 0;
    size_t ignoradas_agora = 0;
    bool viu_espera = false;
    bool memoria_ok = true;

    while (memoria_ok &&
           ler_linha(f, linha, sizeof linha, &tam)) {
        numero_linha++;
        const char *motivo = NULL;

        if (tam > 0 && linha[tam - 1] == '\n') {
            linha[--tam] = '\0';
        } else if (!feof(f)) {
            int ch;
            while ((ch = getc(f)) != '\n' && ch != EOF) {
            }
            motivo = "linha longa demais";
        }
        if (tam > 0 && linha[tam - 1] == '\r') {
            linha[--tam] = '\0';
        }
        if (tam > LINHA_MAX) {
            motivo = "linha longa demais";
        } else if (strlen(linha) != tam) {
            motivo = "byte nulo na linha";
        }

        char situacao = 'E';
        Chamado c;
        if (motivo == NULL) {
            motivo = interpretar(linha, &situacao, &c);
        }
        if (motivo == NULL && situacao == 'A' && viu_espera) {
            motivo = "atendido depois de espera";
        }
        if (motivo == NULL &&
            cadastro_buscar(s->cad, c.numero) != NULL) {
            motivo = "numero repetido";
        }

        if (motivo != NULL) {
            ignoradas_agora++;
            if (erros != NULL) {
                fprintf(erros, "linha %zu ignorada: %s\n",
                        numero_linha, motivo);
            }
        } else if (!sistema_abrir(s, &c)) {
            memoria_ok = false;
        } else if (situacao == 'A') {
            /* ainda não há nenhum 'E': a fila só tem este
             * chamado, e ele vai direto para o histórico */
            memoria_ok = sistema_atender(s, NULL);
        } else {
            viu_espera = true;
        }
    }

    /* a leitura para no fim do arquivo e também em erro */
    bool leitura_ok = !ferror(f);
    fclose(f);
    if (ignoradas != NULL) {
        *ignoradas = ignoradas_agora;
    }
    return memoria_ok && leitura_ok;
}
