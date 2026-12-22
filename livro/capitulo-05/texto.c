#include <stdio.h>
#include <string.h>

int main(void) {
    char nome[] = "Ana";

    printf("sizeof: %zu\n", sizeof nome);
    printf("strlen: %zu\n", strlen(nome));
    for (size_t i = 0; nome[i] != '\0'; i++) {
        printf("[%c]", nome[i]);
    }
    printf("\n");
    return 0;
}
