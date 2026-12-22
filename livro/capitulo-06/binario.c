#include <stdio.h>

int main(void) {
    int saida[3] = {10, 20, 30}, entrada[3] = {0};

    FILE *f = fopen("n.dat", "wb");
    if (f == NULL) {
        return 1;
    }
    size_t gravados = fwrite(saida, sizeof saida[0], 3, f);
    if (fclose(f) != 0 || gravados != 3) {
        perror("n.dat");
        return 1;
    }

    f = fopen("n.dat", "rb");
    if (f == NULL) {
        return 1;
    }
    size_t lidos = fread(entrada, sizeof entrada[0], 3, f);
    fclose(f);

    printf("gravados %zu, lidos %zu, último %d\n",
           gravados, lidos, entrada[2]);
    return 0;
}
