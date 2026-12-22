#include <assert.h>
#include <stdio.h>

int maior(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int main(void) {
    assert(maior(1, 2) == 2);
    assert(maior(2, 1) == 2);
    assert(maior(-5, -9) == -5);
    assert(maior(4, 4) == 4);
    printf("maior: ok\n");
    return 0;
}
