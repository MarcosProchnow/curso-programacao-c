#include "datas.h"

int ano_bissexto(int ano) {
    if (ano % 400 == 0) {
        return 1;
    }
    if (ano % 100 == 0) {
        return 0;
    }
    return ano % 4 == 0;
}

int dias_no_mes(int mes, int ano) {
    switch (mes) {
    case 2:
        if (ano_bissexto(ano)) {
            return 29;
        }
        return 28;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    default:
        return 0; /* o mês não existe */
    }
}

int data_valida(int dia, int mes, int ano) {
    if (ano < 1) {
        return 0;
    }
    return dia >= 1 && dia <= dias_no_mes(mes, ano);
}
