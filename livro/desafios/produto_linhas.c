#include <stdio.h>

typedef struct {
    char nome[20];
    int centavos;
} Produto;

/* Exige n maior que zero. */
int mais_caro(const Produto v[], int n) {
    int maior = 0;
    for (int i = 1; i < n; i++) {
        if (v[i].centavos > v[maior].centavos) {
            maior = i;
        }
    }
    return maior;
}

/* Devolve -1 se não conseguir ler o arquivo. */
long contar_linhas(const char *caminho) {
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return -1;
    }
    long linhas = 0;
    int c, anterior = '\n';
    while ((c = getc(f)) != EOF) {
        if (anterior == '\n') {
            linhas++;   /* começou uma linha */
        }
        anterior = c;
    }
    if (ferror(f)) {
        linhas = -1;
    }
    fclose(f);
    return linhas;
}

int main(void) {
    Produto v[] = {{"mouse", 4990}, {"teclado", 12990},
                   {"cabo", 1550}};
    printf("mais caro: %s\n", v[mais_caro(v, 3)].nome);

    FILE *f = fopen("linhas.txt", "wx");
    if (f == NULL) {
        return 1;
    }
    int escritos = fprintf(f, "um\ndois\ntrês");
    if (fclose(f) != 0 || escritos < 0) {
        return 1;
    }
    printf("linhas: %ld\n", contar_linhas("linhas.txt"));
    remove("linhas.txt");
    return 0;
}
