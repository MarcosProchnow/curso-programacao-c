#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

void converter(const char *texto) {
    char *fim;
    errno = 0;
    long n = strtol(texto, &fim, 10);
    if (fim == texto || *fim != '\0' || errno == ERANGE) {
        printf("'%s': inválido\n", texto);
    } else {
        printf("'%s': %ld\n", texto, n);
    }
}

int main(void) {
    converter("42");
    converter("12abc");
    converter("99999999999999999999");
    return 0;
}
