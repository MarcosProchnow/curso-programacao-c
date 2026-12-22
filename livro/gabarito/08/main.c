#include <assert.h>
#include <stdio.h>

#define CAPACIDADE 100

/* Sem notas, as três funções devolvem -1.0. */
double media(const double notas[], int n) {
    if (n == 0) {
        return -1.0;
    }
    double soma = 0.0;
    for (int i = 0; i < n; i++) {
        soma += notas[i];
    }
    return soma / n;
}

double menor(const double notas[], int n) {
    if (n == 0) {
        return -1.0;
    }
    double m = notas[0];
    for (int i = 1; i < n; i++) {
        if (notas[i] < m) {
            m = notas[i];
        }
    }
    return m;
}

double maior(const double notas[], int n) {
    if (n == 0) {
        return -1.0;
    }
    double m = notas[0];
    for (int i = 1; i < n; i++) {
        if (notas[i] > m) {
            m = notas[i];
        }
    }
    return m;
}

/* TESTES das três funções. O main chama esta função antes
 * de ler as notas. Se um assert falhar, o programa para. */
void testar_funcoes(void) {
    const double uma[] = {6.0};
    const double duas[] = {10.0, 7.0};

    assert(media(uma, 0) == -1.0);
    assert(menor(uma, 0) == -1.0);
    assert(maior(uma, 0) == -1.0);
    assert(media(uma, 1) == 6.0);
    assert(media(duas, 2) == 8.5);
    assert(menor(duas, 2) == 7.0);
    assert(maior(duas, 2) == 10.0);
}

/* PROGRAMA: lê as notas e mostra o resumo. */
int main(void) {
    double notas[CAPACIDADE];
    double nota;
    int n = 0;
    int lidos;

    testar_funcoes();

    while ((lidos = scanf("%lf", &nota)) == 1) {
        int valida = nota >= 0 && nota <= 10;
        if (!valida || n == CAPACIDADE) {
            printf("Nota invalida.\n");
            return 1;
        }
        notas[n] = nota;
        n++;
    }
    if (lidos != EOF) { /* parou em algo que não é número */
        printf("Nota invalida.\n");
        return 1;
    }
    if (n == 0) {
        printf("Nenhuma nota informada.\n");
        return 0;
    }

    printf("Quantidade: %d\n", n);
    printf("Media: %.2f\n", media(notas, n));
    printf("Menor: %.2f\n", menor(notas, n));
    printf("Maior: %.2f\n", maior(notas, n));
    return 0;
}
