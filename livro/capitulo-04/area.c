#include <stdio.h>

double area(double largura, double altura) {
    return largura * altura;
}

int main(void) {
    printf("%.2f\n", area(2.0, 3.5));
    printf("%.2f\n", area(1.5, 4.0));
    return 0;
}
