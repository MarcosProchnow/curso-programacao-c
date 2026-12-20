#include <stdio.h>
#include <string.h>

int main(void)
{
    char nome[16];
    printf("Seu nome: ");
    if (fgets(nome, sizeof nome, stdin) == NULL)
    {
        return 1;
    }
    nome[strcspn(nome, "\n")] = '\0';
    printf("Ola, %s! Voce digitou %zu letras.\n", nome, strlen(nome));
    return 0;
}
