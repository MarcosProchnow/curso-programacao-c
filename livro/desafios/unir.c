#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Quem chama libera. NULL se faltar memória. */
char *unir(const char *a, const char *b) {
    size_t na = strlen(a), nb = strlen(b);
    if (na > SIZE_MAX - nb - 1) {
        return NULL;
    }
    char *novo = malloc(na + nb + 1);
    if (novo != NULL) {
        memcpy(novo, a, na);
        memcpy(novo + na, b, nb + 1);
    }
    return novo;
}

int main(void) {
    char *caminho = unir("dados/", "chamados.txt");
    if (caminho == NULL) {
        return 1;
    }
    printf("%s\n", caminho);
    free(caminho);
    return 0;
}
