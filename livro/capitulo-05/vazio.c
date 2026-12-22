#include <stdio.h>
#include <string.h>

int main(void) {
    char linha[] = "12;;sem prioridade";
    char *inicio = linha;

    for (;;) {
        char *fim = strchr(inicio, ';');
        if (fim != NULL) {
            *fim = '\0';
        }
        printf("<%s>\n", inicio);
        if (fim == NULL) {
            break;
        }
        inicio = fim + 1;
    }
    return 0;
}
