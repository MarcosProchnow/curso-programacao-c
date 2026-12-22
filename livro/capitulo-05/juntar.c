#include <stdio.h>

void juntar(const char *pasta, const char *arquivo) {
    char caminho[16];
    int n = snprintf(caminho, sizeof caminho, "%s/%s",
                     pasta, arquivo);

    if (n < 0 || (size_t)n >= sizeof caminho) {
        printf("não coube: precisa de %d bytes\n", n + 1);
        return;
    }
    printf("%s\n", caminho);
}

int main(void) {
    juntar("dados", "notas.txt");
    juntar("dados", "chamados-de-2026.txt");
    return 0;
}
