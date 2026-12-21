#include <stdio.h>

int soma(int *v, int n)
{
    int total = 0;
    for (int *q = v; q < v + n; q++)
    {
        total += *q;
    }
    return total;
}

int main(void)
{
    int v[5] = {10, 20, 30, 40, 50};
    int *p = v;

    printf("v[0]=%d  *p=%d\n", v[0], *p);
    printf("v[2]=%d  *(p + 2)=%d  p[2]=%d\n", v[2], *(p + 2), p[2]);

    p++;
    printf("depois de p++: *p=%d\n", *p);

    printf("sizeof v: %zu\n", sizeof v);
    printf("sizeof p: %zu\n", sizeof p);

    printf("soma: %d\n", soma(v, 5));
    return 0;
}
