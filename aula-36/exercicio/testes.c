#include <assert.h>
#include <stdio.h>

#include "numeros.h"

int main(void)
{
    assert(eh_primo(2));
    assert(eh_primo(13));
    assert(eh_primo(97));
    assert(!eh_primo(1));
    assert(!eh_primo(0));
    assert(!eh_primo(-7));
    assert(!eh_primo(9));
    assert(!eh_primo(100));

    assert(mdc(12, 18) == 6);
    assert(mdc(17, 5) == 1);
    assert(mdc(0, 9) == 9);
    assert(mdc(9, 0) == 9);
    assert(mdc(0, 0) == 0);
    assert(mdc(-12, 18) == 6);
    assert(mdc(12, -18) == 6);

    assert(soma_divisores(6) == 12);
    assert(soma_divisores(1) == 1);
    assert(soma_divisores(7) == 8);
    assert(soma_divisores(28) == 56);
    assert(soma_divisores(0) == 0);
    assert(soma_divisores(-5) == 0);

    printf("ok\n");
    return 0;
}
