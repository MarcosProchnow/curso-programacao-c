#include <stdio.h>

int main(void) {
    for (int linha = 1; linha <= 4; linha++) {
        for (int coluna = 1; coluna <= linha; coluna++) {
            printf("*");
        }
        printf("\n");
    }
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) {
            continue;
        }
        if (i > 7) {
            break;
        }
        printf("%d ", i);
    }
    printf("\n");
    return 0;
}
