#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 8

typedef struct Par {
    char chave[16];
    int total;
    struct Par *prox;
} Par;

unsigned long hash(const char *s) {
    unsigned long h = 5381;
    while (*s != '\0') {
        h = h * 33 + (unsigned char)*s++;
    }
    return h;
}

int contar(Par *tabela[], const char *chave) {
    if (strlen(chave) >= sizeof tabela[0]->chave) {
        return 0;   /* não cabe: recusa em vez de cortar */
    }
    size_t i = hash(chave) % TAM;
    for (Par *p = tabela[i]; p != NULL; p = p->prox) {
        if (strcmp(p->chave, chave) == 0) {
            p->total++;
            return 1;
        }
    }
    Par *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0;
    }
    snprintf(novo->chave, sizeof novo->chave, "%s", chave);
    novo->total = 1;
    novo->prox = tabela[i];
    tabela[i] = novo;
    return 1;
}

int main(void) {
    Par *tabela[TAM] = {NULL};
    const char *palavras[] = {
        "rede", "disco", "email", "rede", "senha", "rede"
    };

    for (int i = 0; i < 6; i++) {
        if (!contar(tabela, palavras[i])) {
            printf("não contada: %s\n", palavras[i]);
        }
    }
    for (int i = 0; i < TAM; i++) {
        while (tabela[i] != NULL) {
            Par *p = tabela[i];
            printf("%s: %d\n", p->chave, p->total);
            tabela[i] = p->prox;
            free(p);
        }
    }
    return 0;
}
