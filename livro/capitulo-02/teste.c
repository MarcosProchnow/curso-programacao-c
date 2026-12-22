#include <assert.h>
#include <stdio.h>

int main(void) {
    const double MILHAS_POR_KM = 0.621371;

    assert(10 / 3 == 3);
    assert(10 % 3 == 1);
    assert(100 * MILHAS_POR_KM > 62.0);
    printf("todos os testes passaram\n");
    return 0;
}
