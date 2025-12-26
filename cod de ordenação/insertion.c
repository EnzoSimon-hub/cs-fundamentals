#include <stdio.h>
#include <stdlib.h>

int main() {
    int *a;
    int i, j, key;

    a = (int *)malloc(1000000 * sizeof(int));
    if (a == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    for (i = 0; i < 1000000; i++) {
        a[i] = 999999-i;
    }

    for (j = 1; j < 1000000; j++) {
        key = a[j];
        i = j - 1;
        while (i >= 0 && a[i] > key) {
            a[i + 1] = a[i];
            i = i - 1;
        }
        a[i + 1] = key;
    }

    for (i = 0; i < 1000000; i++) {
        printf("%d ", a[i]);
    }

    free(a);

    return 0;
}