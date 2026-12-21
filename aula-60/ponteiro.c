#include <stdio.h>

int main(void)
{
    int idade = 30;
    printf("idade vale %d\n", idade);
    printf("idade mora em %p\n", (void *)&idade);

    int *p = &idade;
    printf("p guarda %p\n", (void *)p);
    printf("o valor apontado vale %d\n", *p);

    *p = 31;
    printf("idade agora vale %d\n", idade);

    printf("tamanho de int: %zu\n", sizeof(int));
    printf("tamanho de p: %zu\n", sizeof p);

    int *nada = NULL;
    printf("nada guarda %p\n", (void *)nada);
    return 0;
}
