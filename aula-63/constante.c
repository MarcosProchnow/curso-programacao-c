#include <stdio.h>
#include <string.h>

int soma(const int *v, int n)
{
    int total = 0;
    for (int i = 0; i < n; i++)
    {
        total += v[i];
    }
    return total;
}

void trocar_bytes(void *a, void *b, size_t n)
{
    unsigned char temp[16];
    memcpy(temp, a, n);
    memcpy(a, b, n);
    memcpy(b, temp, n);
}

int main(void)
{
    int v[3] = {1, 2, 3};
    printf("soma: %d\n", soma(v, 3));

    int x = 7;
    int y = 9;
    trocar_bytes(&x, &y, sizeof x);
    printf("ints: x=%d y=%d\n", x, y);

    double d = 1.5;
    double e = 2.5;
    trocar_bytes(&d, &e, sizeof d);
    printf("doubles: d=%.1f e=%.1f\n", d, e);
    return 0;
}
