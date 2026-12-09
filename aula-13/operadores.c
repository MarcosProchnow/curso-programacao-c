#include <stdio.h>

int main(void)
{
    int a = 17;
    int b = 5;
    printf("Soma: %d\n", a + b);
    printf("Subtracao: %d\n", a - b);
    printf("Multiplicacao: %d\n", a * b);
    printf("Divisao: %d\n", a / b);
    printf("Resto: %d\n", a % b);
    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);
    int contador = 10;
    contador += 5;
    contador++;
    printf("Contador: %d\n", contador);
    printf("a maior que b? %d\n", a > b);
    printf("a igual a b? %d\n", a == b);
    printf("a entre 10 e 20? %d\n", a >= 10 && a <= 20);
    printf("Metade de 10: %.1f\n", 10 / 2.0);
    return 0;
}
