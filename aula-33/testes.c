#include <assert.h>
#include <stdio.h>

int eh_impar(int n)
{
    return n % 2 != 0;
}

int maximo(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

int eh_par(int n)
{
    return n % 2 == 0;
}

int fatorial(int n)
{
    int resultado = 1;
    for (int i = 2; i <= n; i++)
    {
        resultado *= i;
    }
    return resultado;
}

int main(void)
{
    assert(maximo(3, 8) == 8);
    assert(maximo(8, 3) == 8);
    assert(maximo(5, 5) == 5);
    assert(maximo(-4, -9) == -4);
    assert(eh_par(10));
    assert(!eh_par(7));
    assert(eh_par(0));
    assert(eh_par(-4));
    assert(eh_impar(7));
    assert(!eh_impar(8));
    assert(eh_impar(-7));
    assert(fatorial(0) == 1);
    assert(fatorial(1) == 1);
    assert(fatorial(5) == 120);
    assert(fatorial(10) == 3628800);
    printf("Todos os testes passaram\n");
    return 0;
}
