#include <stdio.h>

#define QUADRADO(x) ((x) * (x))
#define MAXIMO(a, b) ((a) > (b) ? (a) : (b))

int main(void)
{
    printf("QUADRADO(4) = %d\n", QUADRADO(4));
    printf("QUADRADO(2 + 3) = %d\n", QUADRADO(2 + 3));
    int i = 5;
    printf("MAXIMO(i++, 3) = %d\n", MAXIMO(i++, 3));
    printf("i = %d\n", i);
    return 0;
}
