#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ranking.h"

/* Escolha dos algoritmos:
 * - Ordenar: qsort, já pronto e testado. O critério fica no
 *   comparador.
 * - Achar o nome: busca linear, O(n). O vetor está em ordem
 *   de pontos, e a busca binária só serve para a chave da
 *   ordenação. */

static int comparar(const void *a, const void *b) {
    const Jogador *x = a, *y = b;
    if (x->pontos != y->pontos) {
        return (x->pontos < y->pontos) -
               (x->pontos > y->pontos);
    }
    return strcmp(x->nome, y->nome);
}

/* Separa nome;pontos e confere as duas partes. */
static bool ler_jogador(char *linha, Jogador *j) {
    linha[strcspn(linha, "\n")] = '\0';
    char *separador = strchr(linha, ';');
    if (separador == NULL) {
        return false;
    }
    *separador = '\0'; /* agora linha é só o nome */
    if (linha[0] == '\0' || strlen(linha) >= NOME_MAX) {
        return false;
    }

    const char *texto = separador + 1;
    char *fim;
    errno = 0;
    long pontos = strtol(texto, &fim, 10);
    if (fim == texto || *fim != '\0' || errno == ERANGE ||
        pontos < INT_MIN || pontos > INT_MAX) {
        return false;
    }
    strcpy(j->nome, linha); /* o tamanho já foi conferido */
    j->pontos = (int)pontos;
    return true;
}

bool ranking_carregar(const char *caminho, Jogador *v,
                      size_t max, size_t *n) {
    *n = 0;
    FILE *arq = fopen(caminho, "r");
    if (arq == NULL) {
        return false;
    }

    char linha[128];
    size_t lidos = 0;
    bool ok = true;
    while (ok && fgets(linha, sizeof linha, arq) != NULL) {
        bool inteira =
            strchr(linha, '\n') != NULL || feof(arq);
        ok = inteira && lidos < max &&
             ler_jogador(linha, &v[lidos]);
        lidos++;
    }
    if (ferror(arq)) {
        ok = false;
    }
    fclose(arq);
    if (ok) {
        *n = lidos;
    }
    return ok;
}

void ranking_ordenar(Jogador *v, size_t n) {
    qsort(v, n, sizeof *v, comparar);
}

size_t ranking_posicao(const Jogador *v, size_t n,
                       const char *nome) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(v[i].nome, nome) == 0) {
            /* volta até o primeiro com os mesmos pontos */
            while (i > 0 && v[i - 1].pontos == v[i].pontos) {
                i--;
            }
            return i + 1;
        }
    }
    return 0;
}
