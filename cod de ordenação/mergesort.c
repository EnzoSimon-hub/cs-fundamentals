#include <stdio.h>
#include <stdlib.h>

void print(int i, int f, int *x) {
    for (int k = i; k <= f; k++) {
        printf("|%d|", x[k]);
    }
    printf("\n");
}

void sort(int i, int m, int f, int *x) {
    int tam = f - i + 1;
    int v[tam];
    int k = 0;
    int ini = i, fim1 = m;
    int ini2 = m + 1, fim2 = f;

    printf("Merging: ");
    print(i, f, x);

    while (ini <= fim1 && ini2 <= fim2) {
        if (x[ini] <= x[ini2]) {
            v[k++] = x[ini++];
        } else {
            v[k++] = x[ini2++];
        }
    }

    while (ini <= fim1) {
        v[k++] = x[ini++];
    }

    while (ini2 <= fim2) {
        v[k++] = x[ini2++];
    }

    for (int j = i, p = 0; p < tam; p++, j++) {
        x[j] = v[p];
    }

    printf("Result after merge: ");
    print(i, f, x);
    printf("\n");
}

void mergesort(int i, int f, int *x) {
    printf("Dividing: ");
    print(i, f, x);

    if (i < f) {
        int m = (i + f) / 2;
        mergesort(i, m, x);
        mergesort(m + 1, f, x);
        sort(i, m, f, x);
    }
}

int main() {
    int x[10];
    for (int i = 0; i < 10; i++) {
        x[i] = 10 - i; // array 10, 9, 8, ..., 1
    }

    printf("Initial array: ");
    print(0, 9, x);
    printf("\n");

    mergesort(0, 9, x);

    printf("Final sorted array: ");
    print(0, 9, x);
}
