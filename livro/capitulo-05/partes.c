#include <stdio.h>
#include <string.h>

int main(void) {
    char linha[] = "maçã;3;2.50";
    char copia[40];

    snprintf(copia, sizeof copia, "%s", linha);
    for (char *p = strtok(copia, ";"); p != NULL;
         p = strtok(NULL, ";")) {
        printf("campo: %s\n", p);
    }
    printf("original: %s\n", linha);
    return 0;
}
