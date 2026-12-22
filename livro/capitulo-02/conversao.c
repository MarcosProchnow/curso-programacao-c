#include <stdio.h>

int main(void) {
    int a = 7, b = 2;
    char letra = 'A';

    printf("inteira: %d\n", a / b);
    printf("real: %.2f\n", (double)a / b);
    printf("tarde demais: %.2f\n", (double)(a / b));
    printf("código de %c: %d\n", letra, letra);
    return 0;
}
