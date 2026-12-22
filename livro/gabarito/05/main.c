#include <stdio.h>

int main(void) {
    const int SECRETO = 7;
    const int LIMITE = 5;
    int palpite = 0; /* o secreto nunca é 0 */
    int tentativa = 0;

    while (palpite != SECRETO && tentativa < LIMITE) {
        tentativa++;
        printf("Tentativa %d: ", tentativa);
        if (scanf("%d", &palpite) != 1) {
            return 1;
        }
        if (palpite < SECRETO) {
            printf("Muito baixo\n");
        } else if (palpite > SECRETO) {
            printf("Muito alto\n");
        }
    }

    if (palpite == SECRETO) {
        printf("Acertou na tentativa %d\n", tentativa);
    } else {
        printf("Acabaram as tentativas. ");
        printf("O numero era %d\n", SECRETO);
    }
    return 0;
}
