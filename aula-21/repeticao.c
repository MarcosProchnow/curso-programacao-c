#include <stdio.h>

int main(void)
{
    int contador = 1;
    while (contador <= 3)
    {
        printf("Volta %d\n", contador);
        contador++;
    }
    int numero;
    int soma = 0;
    printf("Digite numeros, 0 para terminar: ");
    scanf("%d", &numero);
    while (numero != 0)
    {
        soma += numero;
        scanf("%d", &numero);
    }
    printf("Soma: %d\n", soma);
    return 0;
}
