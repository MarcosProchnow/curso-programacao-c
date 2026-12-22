#include <stdio.h>

int main(void) {
    char tab[3][3] = {
        {'X', 'O', ' '},
        {' ', 'X', ' '},
        {'O', ' ', 'X'}
    };

    for (int l = 0; l < 3; l++) {
        printf("%c|%c|%c\n", tab[l][0], tab[l][1], tab[l][2]);
    }
    if (tab[0][0] == 'X' && tab[1][1] == 'X'
        && tab[2][2] == 'X') {
        printf("X venceu na diagonal\n");
    }
    return 0;
}
