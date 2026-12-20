#include <assert.h>
#include <stdio.h>

#include "datas.h"

int main(void)
{
    assert(ano_bissexto(2024));
    assert(ano_bissexto(2000));
    assert(!ano_bissexto(2023));
    assert(!ano_bissexto(1900));
    assert(ano_bissexto(1600));

    assert(dias_no_mes(1, 2023) == 31);
    assert(dias_no_mes(4, 2023) == 30);
    assert(dias_no_mes(2, 2023) == 28);
    assert(dias_no_mes(2, 2024) == 29);
    assert(dias_no_mes(12, 2023) == 31);
    assert(dias_no_mes(0, 2023) == 0);
    assert(dias_no_mes(13, 2023) == 0);

    assert(data_valida(31, 12, 2024));
    assert(data_valida(29, 2, 2024));
    assert(!data_valida(29, 2, 2023));
    assert(!data_valida(31, 4, 2024));
    assert(!data_valida(0, 5, 2024));
    assert(!data_valida(10, 0, 2024));
    assert(!data_valida(10, 13, 2024));
    assert(!data_valida(10, 5, 0));
    assert(!data_valida(10, 5, -3));

    printf("ok\n");
    return 0;
}
