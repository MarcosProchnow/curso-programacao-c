#include <stdio.h>

int main(void) {
    int n = 0;

    while (n < 1 || n > 10) {
        printf("Número de 1 a 10:\n");
        int lidos = scanf("%d", &n);
        if (lidos == EOF) {
            return 1;
        }
        if (lidos != 1) {
            n = 0;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    printf("escolhido: %d\n", n);
    return 0;
}
