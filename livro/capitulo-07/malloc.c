#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;

    if (scanf("%d", &n) != 1 || n <= 0 || n > 1000) {
        return 1;
    }
    int *v = malloc((size_t)n * sizeof *v);
    if (v == NULL) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        v[i] = i * i;
        printf("%d ", v[i]);
    }
    printf("\n");
    free(v);
    return 0;
}
