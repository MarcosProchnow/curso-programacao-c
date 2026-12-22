#include <stdio.h>

int main(void) {
    FILE *f = fopen("dados.txt", "w");
    if (f == NULL) {
        perror("dados.txt");
        return 1;
    }
    int gravou = fprintf(f, "1;Impressora\n2;Rede\n") > 0;
    if (fclose(f) != 0 || !gravou) {
        perror("dados.txt");
        return 1;
    }

    f = fopen("dados.txt", "r");
    if (f == NULL) {
        perror("dados.txt");
        return 1;
    }
    char linha[80];
    int numero;
    char titulo[40];
    while (fgets(linha, sizeof linha, f) != NULL) {
        if (sscanf(linha, "%d;%39[^\n]",
                   &numero, titulo) == 2) {
            printf("%d -> %s\n", numero, titulo);
        }
    }
    fclose(f);
    return 0;
}
