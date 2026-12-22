#include <stdio.h>

int main(void) {
    const double MILHAS_POR_KM = 0.621371;
    double km = 0.0;

    if (scanf("%lf", &km) != 1) {
        return 1;
    }
    printf("Metros: %.2f\n", km * 1000);
    printf("Milhas: %.2f\n", km * MILHAS_POR_KM);
    return 0;
}
