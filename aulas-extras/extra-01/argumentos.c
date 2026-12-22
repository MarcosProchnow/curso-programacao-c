#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("uso: %s numero...\n", argv[0]);
        return 1;
    }
    long soma = 0;
    for (int i = 1; i < argc; i++) {
        char *fim;
        errno = 0;
        long n = strtol(argv[i], &fim, 10);
        if (fim == argv[i] || *fim != '\0' || errno == ERANGE) {
            printf("não é um número: %s\n", argv[i]);
            return 1;
        }
        soma += n;
    }
    printf("soma: %ld\n", soma);
    return 0;
}
