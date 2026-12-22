#include <stdio.h>

int main(void) {
    int idade = 30;
    int *p = &idade;

    if (p == &idade) {
        printf("p guarda o endereço de idade\n");
    }
    printf("valor apontado: %d\n", *p);

    *p = 31;
    printf("idade agora: %d\n", idade);
    return 0;
}
