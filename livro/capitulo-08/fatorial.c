#include <stdio.h>

long fatorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * fatorial(n - 1);
}

int main(void) {
    printf("%ld\n", fatorial(5));
    printf("%ld\n", fatorial(10));
    return 0;
}
