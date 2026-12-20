#include <stdio.h>

int sem_memoria(void)
{
    int contador = 0;
    contador++;
    return contador;
}

int com_memoria(void)
{
    static int contador = 0;
    contador++;
    return contador;
}

int proximo_id(void)
{
    static int ultimo = 100;
    ultimo++;
    return ultimo;
}

int main(void)
{
    int x = 10;
    {
        int x = 99;
        printf("Dentro do bloco: %d\n", x);
    }
    printf("Fora do bloco: %d\n", x);
    for (int i = 0; i < 3; i++)
    {
        printf("sem_memoria: %d, com_memoria: %d\n", sem_memoria(), com_memoria());
    }
    printf("Fim\n");
    printf("Pedido %d\n", proximo_id());
    printf("Pedido %d\n", proximo_id());
    printf("Pedido %d\n", proximo_id());
    return 0;
}
