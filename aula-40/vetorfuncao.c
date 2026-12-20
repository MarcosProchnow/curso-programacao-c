#include <stdio.h>

int soma(const int v[], int n)
{
    int total = 0;
    for (int i = 0; i < n; i++)
    {
        total += v[i];
    }
    return total;
}

void dobrar(int v[], int n)
{
    for (int i = 0; i < n; i++)
    {
        v[i] *= 2;
    }
}

int main(void)
{
    int a[4] = {1, 2, 3, 4};
    int n = sizeof a / sizeof a[0];
    printf("Soma: %d\n", soma(a, n));
    dobrar(a, n);
    printf("Depois de dobrar: %d %d %d %d\n", a[0], a[1], a[2], a[3]);
    printf("Soma: %d\n", soma(a, n));
    return 0;
}
