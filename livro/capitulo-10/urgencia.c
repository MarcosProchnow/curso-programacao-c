#include <stdio.h>

#define CAP 32

typedef struct {
    int prioridade;           /* 1 é a mais urgente */
    unsigned long chegada;
    const char *titulo;
} Chamado;

typedef struct {
    Chamado v[CAP];
    int n;
    unsigned long proxima;    /* próximo número de chegada */
} Fila;

int vem_antes(const Chamado *a, const Chamado *b) {
    if (a->prioridade != b->prioridade) {
        return a->prioridade < b->prioridade;
    }
    return a->chegada < b->chegada;
}

void trocar(Chamado *a, Chamado *b) {
    Chamado t = *a;
    *a = *b;
    *b = t;
}

int entrar(Fila *f, int prioridade, const char *titulo) {
    if (f->n == CAP) {
        return 0;
    }
    int i = f->n++;
    f->v[i] = (Chamado){prioridade, f->proxima++, titulo};
    while (i > 0 && vem_antes(&f->v[i], &f->v[(i - 1) / 2])) {
        trocar(&f->v[i], &f->v[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    return 1;
}

int atender(Fila *f, Chamado *saida) {
    if (f->n == 0) {
        return 0;
    }
    *saida = f->v[0];
    f->v[0] = f->v[--f->n];
    int i = 0;
    for (;;) {
        int m = i, e = 2 * i + 1, d = e + 1;
        if (e < f->n && vem_antes(&f->v[e], &f->v[m])) {
            m = e;
        }
        if (d < f->n && vem_antes(&f->v[d], &f->v[m])) {
            m = d;
        }
        if (m == i) {
            break;
        }
        trocar(&f->v[i], &f->v[m]);
        i = m;
    }
    return 1;
}

int main(void) {
    Fila f = {.n = 0};
    int ok = entrar(&f, 3, "trocar o mouse")
          && entrar(&f, 2, "sem acesso à rede")
          && entrar(&f, 1, "servidor parado")
          && entrar(&f, 2, "impressora travada")
          && entrar(&f, 2, "senha expirada");
    if (!ok) {
        return 1;
    }
    Chamado c;
    while (atender(&f, &c)) {
        printf("%d %s\n", c.prioridade, c.titulo);
    }
    return 0;
}
