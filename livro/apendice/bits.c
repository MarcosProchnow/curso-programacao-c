#include <stdio.h>

#define LER      (1u << 0)
#define ESCREVER (1u << 1)
#define EXECUTAR (1u << 2)

int main(void) {
    unsigned permissoes = LER | ESCREVER;

    printf("valor: %u\n", permissoes);
    printf("pode escrever? %d\n",
           (permissoes & ESCREVER) != 0);
    permissoes &= ~ESCREVER;
    printf("depois de retirar: %u\n", permissoes);
    return 0;
}
