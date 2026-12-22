#include <stdio.h>

void dobrar(int n);
int dobro(int n);

int main(void) {
    int x = 5;

    dobrar(x);
    printf("depois de dobrar: %d\n", x);

    x = dobro(x);
    printf("depois de dobro:  %d\n", x);
    return 0;
}

void dobrar(int n) {
    n = n * 2;
}

int dobro(int n) {
    return n * 2;
}
