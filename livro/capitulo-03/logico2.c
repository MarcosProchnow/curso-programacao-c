#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int hora = 14;
    bool manha = hora >= 8 && hora < 12;
    bool tarde = hora >= 13 && hora < 18;
    bool aberto = manha || tarde;

    if (aberto) {
        printf("aberto\n");
    }
    printf("manha vale %d, tarde vale %d\n", manha, tarde);
    return 0;
}
