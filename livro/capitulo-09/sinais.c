#include <stdio.h>

#define CAPACIDADE 16

int main(void) {
    char pilha[CAPACIDADE];
    int topo = 0, ok = 1;
    const char *texto = "{[()]}";

    for (int i = 0; texto[i] != '\0' && ok; i++) {
        char c = texto[i];
        if (c == '(' || c == '[' || c == '{') {
            if (topo == CAPACIDADE) {
                printf("texto com níveis demais\n");
                return 1;
            }
            pilha[topo++] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            char par = '{';
            if (c == ')') {
                par = '(';
            } else if (c == ']') {
                par = '[';
            }
            ok = topo > 0 && pilha[--topo] == par;
        }
    }
    printf("%s: %s\n", texto,
           ok && topo == 0 ? "equilibrado"
                           : "desequilibrado");
    return 0;
}
