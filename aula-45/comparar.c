#include <stdio.h>
#include <string.h>

int main(void)
{
    char a[] = "casa";
    char b[] = "casa";
    printf("a == b: %d\n", a == b);
    printf("strcmp(a, b): %d\n", strcmp(a, b));
    printf("casa antes de caso: %d\n", strcmp("casa", "caso") < 0);
    char destino[16];
    strcpy(destino, a);
    printf("copia: %s\n", destino);
    snprintf(destino, sizeof destino, "%s-%s", a, "mundo");
    printf("%s tem %zu letras\n", destino, strlen(destino));
    return 0;
}
