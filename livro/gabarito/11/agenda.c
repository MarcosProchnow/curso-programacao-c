#include <stdio.h>
#include <string.h>

#include "agenda.h"

/* Devolve a nova quantidade, ou n se recusar o contato. */
int adicionar(Contato lista[], int n, Contato novo) {
    if (n >= MAX_CONTATOS || novo.nome[0] == '\0') {
        return n;
    }
    lista[n] = novo;
    return n + 1;
}

/* Devolve o índice do contato, ou -1 se não achar. */
int buscar(const Contato lista[], int n, const char nome[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

/* Devolve 1 se gravou tudo e 0 se algo falhou. */
int salvar(const char caminho[], const Contato lista[],
           int n) {
    FILE *arq = fopen(caminho, "w");
    if (arq == NULL) {
        return 0;
    }
    int ok = 1;
    for (int i = 0; i < n; i++) {
        if (fprintf(arq, "%s;%s\n", lista[i].nome,
                    lista[i].telefone) < 0) {
            ok = 0;
        }
    }
    if (fclose(arq) != 0) {
        ok = 0;
    }
    return ok;
}

/* Devolve quantos contatos leu. Arquivo ausente: 0. */
int carregar(const char caminho[], Contato lista[], int max) {
    FILE *arq = fopen(caminho, "r");
    if (arq == NULL) {
        return 0;
    }
    int n = 0;
    char linha[128];
    while (n < max &&
           fgets(linha, sizeof linha, arq) != NULL) {
        size_t tam = strlen(linha);
        if (tam == sizeof linha - 1 &&
            linha[tam - 1] != '\n') {
            /* encheu o vetor: descarta o resto da linha */
            int ch, sobra = 0;
            while ((ch = getc(arq)) != '\n' && ch != EOF) {
                sobra = 1;
            }
            if (sobra) {
                continue;
            }
        }
        Contato c;
        char fim = '\n'; /* o que vem depois do telefone */
        if (sscanf(linha, "%40[^;];%20[^\n]%c", c.nome,
                   c.telefone, &fim) >= 2 &&
            fim == '\n') {
            lista[n] = c;
            n++;
        }
    }
    fclose(arq);
    return n;
}
