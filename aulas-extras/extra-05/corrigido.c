#include <stdio.h>
#include <string.h>

typedef struct {
    int numero;
    char titulo[32];
} Chamado;

static Chamado *buscar(Chamado v[], int n, int numero) {
    for (int i = 0; i < n; i++) {
        if (v[i].numero == numero) {
            return &v[i];
        }
    }
    return NULL;
}

int main(void) {
    Chamado v[2] = {{1, "Impressora"}, {2, "Rede"}};
    Chamado *c = buscar(v, 2, 3);
    if (c == NULL) {
        printf("chamado não encontrado\n");
        return 0;
    }
    printf("%zu\n", strlen(c->titulo));
    return 0;
}
