#include <stdio.h>

typedef struct
{
    int x;
    int y;
} Ponto;

void trocar_errada(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
}

void trocar(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int dividir(int dividendo, int divisor, int *quociente, int *resto)
{
    if (divisor == 0)
    {
        return 0;
    }
    *quociente = dividendo / divisor;
    *resto = dividendo % divisor;
    return 1;
}

void mover(Ponto *p, int dx, int dy)
{
    p->x += dx;
    p->y += dy;
}

int main(void)
{
    int a = 3;
    int b = 8;

    trocar_errada(a, b);
    printf("errada: a=%d b=%d\n", a, b);

    trocar(&a, &b);
    printf("certa: a=%d b=%d\n", a, b);

    int q;
    int r;
    if (dividir(17, 5, &q, &r))
    {
        printf("17 por 5: quociente %d, resto %d\n", q, r);
    }

    Ponto p = {1, 2};
    mover(&p, 10, 20);
    printf("ponto: %d, %d\n", p.x, p.y);
    return 0;
}
