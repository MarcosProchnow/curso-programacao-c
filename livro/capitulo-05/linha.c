#include <stdio.h>
#include <string.h>

int main(void) {
    char nome[30];

    if (fgets(nome, sizeof nome, stdin) == NULL) {
        return 1;
    }
    if (strchr(nome, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    nome[strcspn(nome, "\n")] = '\0';
    printf("olá, %s\n", nome);
    return 0;
}
