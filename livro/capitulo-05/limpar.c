#include <ctype.h>
#include <stdio.h>

int main(void) {
    const char *codigo = "ab-12 c";
    char limpo[16];
    size_t n = 0;

    for (size_t i = 0; codigo[i] != '\0'; i++) {
        unsigned char c = (unsigned char)codigo[i];
        if (isalnum(c) && n < sizeof limpo - 1) {
            limpo[n] = (char)toupper(c);
            n++;
        }
    }
    limpo[n] = '\0';
    printf("%s\n", limpo);
    return 0;
}
