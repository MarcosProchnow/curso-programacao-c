#include <stdio.h>
#include <string.h>

int main(void) {
    char linha[] = "12;2;Sem acesso à rede";
    for (char *p = strtok(linha, ";"); p != NULL; p = strtok(NULL, ";")) {
        printf("[%s]\n", p);
    }

    char vazio[] = "12;;sem prioridade";
    int campos = 0;
    for (char *p = strtok(vazio, ";"); p != NULL; p = strtok(NULL, ";")) {
        campos++;
    }
    printf("campos encontrados: %d\n", campos);

    char texto[] = "12;;sem prioridade";
    char *inicio = texto;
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
