#include <limits.h>
#include <stdio.h>

int main(void) {
    const int DIAS = 7;

    printf("dias na semana: %d\n", DIAS);
    printf("maior int: %d\n", INT_MAX);
    printf("bytes de char, int e double: %zu %zu %zu\n",
           sizeof(char), sizeof(int), sizeof(double));
    return 0;
}
