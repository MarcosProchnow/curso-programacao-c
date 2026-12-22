#include <assert.h>
#include <stdio.h>
#include "contador.h"
int main(void) {
    assert(contador_proximo() == 1);
    assert(contador_proximo() == 2);
    printf("contador: ok\n");
    return 0;
}
