#include <stdio.h>

#define PI 3.14159
#define LIMITE 5

int main(void)
{
    double raio = 2.0;
    printf("Area: %.2f\n", PI * raio * raio);
    for (int i = 1; i <= LIMITE; i++)
    {
        printf("%d ", i);
    }
    printf("\n");
#ifdef DEPURAR
    printf("Modo de depuracao ligado\n");
#endif
    return 0;
}
