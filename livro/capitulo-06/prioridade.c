#include <stdio.h>

typedef enum { ALTA = 1, MEDIA, BAIXA } Prioridade;

typedef struct {
    int numero;
    Prioridade prioridade;
} Chamado;

const char *nome(Prioridade p) {
    switch (p) {
    case ALTA:
        return "alta";
    case MEDIA:
        return "média";
    case BAIXA:
        return "baixa";
    }
    return "?";
}

int main(void) {
    Chamado fila[] = {{10, BAIXA}, {11, ALTA}, {12, MEDIA}};

    for (int i = 0; i < 3; i++) {
        printf("#%d %s\n", fila[i].numero,
               nome(fila[i].prioridade));
    }
    return 0;
}
