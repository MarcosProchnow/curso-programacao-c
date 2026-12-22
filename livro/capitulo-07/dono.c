#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *copiar(const char *texto) {
    size_t n = strlen(texto) + 1;
    char *p = malloc(n);
    if (p != NULL) {
        memcpy(p, texto, n);
    }
    return p;
}

int main(void) {
    char *nome = copiar("Ana");
    char *setor = copiar("Suporte");
    int ok = nome != NULL && setor != NULL;

    if (ok) {
        nome[0] = 'E';
        printf("%s, %s\n", nome, setor);
    }
    free(setor);
    free(nome);
    return ok ? 0 : 1;
}
