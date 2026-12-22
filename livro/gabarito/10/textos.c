#include "textos.h"

static int eh_separador(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

int contar_palavras(const char texto[]) {
    int total = 0;
    int dentro = 0; /* 1 enquanto percorre uma palavra */
    for (int i = 0; texto[i] != '\0'; i++) {
        if (eh_separador(texto[i])) {
            dentro = 0;
        } else if (!dentro) {
            dentro = 1;
            total++;
        }
    }
    return total;
}

int contar_letras(const char texto[]) {
    int total = 0;
    for (int i = 0; texto[i] != '\0'; i++) {
        char c = texto[i];
        if ((c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z')) {
            total++;
        }
    }
    return total;
}

int tamanho_maior_palavra(const char texto[]) {
    int maior = 0;
    int atual = 0;
    for (int i = 0; texto[i] != '\0'; i++) {
        if (eh_separador(texto[i])) {
            atual = 0;
        } else {
            atual++;
            if (atual > maior) {
                maior = atual;
            }
        }
    }
    return maior;
}
