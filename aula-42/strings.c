#include <stdio.h>
#include <string.h>

int main(void)
{
    char nome[] = "Ana";
    printf("%s\n", nome);
    printf("sizeof: %zu, strlen: %zu\n", sizeof nome, strlen(nome));
    int contador = 0;
    while (nome[contador] != '\0')
    {
        contador++;
    }
    printf("contador: %d\n", contador);
    nome[0] = 'E';
    printf("%s\n", nome);
    char curto[10] = "Oi";
    printf("%s ocupa %zu, tem %zu\n", curto, sizeof curto, strlen(curto));
    return 0;
}
