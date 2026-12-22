#include <stdio.h>

int main(void) {
    int divisor = 0, idade = 20, convite = 0;

    if (divisor != 0 && 100 / divisor > 1) {
        printf("maior que um\n");
    } else {
        printf("divisão não feita\n");
    }
    if (idade >= 18 || convite) {
        printf("pode entrar\n");
    }
    return 0;
}
