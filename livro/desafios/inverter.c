#include <stdio.h>
#include <string.h>

void inverter(char s[]) {
    size_t n = strlen(s);
    for (size_t i = 0; i < n / 2; i++) {
        char guardado = s[i];
        s[i] = s[n - 1 - i];
        s[n - 1 - i] = guardado;
    }
}

int contar(const char s[], char letra) {
    int total = 0;
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == letra) {
            total++;
        }
    }
    return total;
}

int main(void) {
    char palavra[] = "roma";
    inverter(palavra);
    printf("%s\n", palavra);
    printf("%d\n", contar("banana", 'a'));
    return 0;
}
