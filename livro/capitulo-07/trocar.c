#include <stdio.h>

void trocar_errada(int a, int b) {
    int t = a;
    a = b;
    b = t;
}

void trocar(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int main(void) {
    int x = 1, y = 2;

    trocar_errada(x, y);
    printf("por cópia:    x=%d y=%d\n", x, y);

    trocar(&x, &y);
    printf("por endereço: x=%d y=%d\n", x, y);
    return 0;
}
