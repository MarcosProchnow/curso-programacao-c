#include <stdio.h>

typedef struct Item {
    const char *nome;
    long bytes;
    const struct Item *filho;   /* primeiro filho */
    const struct Item *irmao;   /* próximo irmão */
} Item;

long total(const Item *p) {
    long soma = p->bytes;
    for (const Item *f = p->filho; f != NULL; f = f->irmao) {
        soma += total(f);
    }
    return soma;
}

void mostrar(const Item *p, int nivel) {
    printf("%*s%s: %ld\n", 2 * nivel, "", p->nome, total(p));
    for (const Item *f = p->filho; f != NULL; f = f->irmao) {
        mostrar(f, nivel + 1);
    }
}

int main(void) {
    Item manual = {"manual.txt", 5000, NULL, NULL};
    Item docs = {"docs", 0, &manual, NULL};
    Item rede = {"rede.c", 800, NULL, NULL};
    Item inicio = {"main.c", 1200, NULL, &rede};
    Item src = {"src", 0, &inicio, &docs};
    Item projeto = {"projeto", 0, &src, NULL};

    mostrar(&projeto, 0);
    return 0;
}
