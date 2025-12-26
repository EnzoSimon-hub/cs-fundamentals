#include <stdio.h>
#include <stdlib.h>

int main() {
    int *x, i, j, aux;
    
    x = (int *)malloc(1000 * sizeof(int));
    if (x == NULL) {
        printf("Erro ao alocar memória\n");
        return 1;
    }
    
    for (i = 0; i < 1000; i++) {
       x[i]=i;
    }

    for (i = 0; i < 999; i++) {
        for (j = 999; j >= i + 1; j--) {
            if (x[j] < x[j - 1]) {
                aux = x[j];
                x[j] = x[j - 1];
                x[j - 1] = aux;
            }
        }
    }

    for (i = 0; i < 1000; i++) {
        printf("%d ", x[i]);
    }

free(x);
    return 0;
}