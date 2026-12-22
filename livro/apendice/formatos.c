#include <stdio.h>

int main(void) {
    printf("[%5d] [%-5d] [%05d]\n", 42, 42, 42);
    printf("[%8s] [%-8s] [%.3s]\n", "rede", "rede", "rede");
    printf("[%8.2f] [%.0f]\n", 3.14159, 3.14159);
    printf("%u em base 16: %x\n", 255u, 255u);
    printf("%lld\n", 9000000000LL);
    return 0;
}
