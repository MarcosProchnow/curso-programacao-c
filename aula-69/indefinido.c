#include <limits.h>
#include <stdio.h>

int main(void)
{
    int grande = INT_MAX;
    printf("INT_MAX + 1 = %d\n", grande + 1);

    int v[3] = {1, 2, 3};
    int indice = 3;
    printf("v[3] = %d\n", v[indice]);

    int zero = 0;
    printf("10 / 0 = %d\n", 10 / zero);

    int deslocar = 40;
    printf("1 << 40 = %d\n", 1 << deslocar);
    return 0;
}
