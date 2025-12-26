#include <stdio.h>
 
#define N 7
 
// Função para decomposição LU (sem pivoteamento)
void lu_decomposition(double A[N][N], double L[N][N], double U[N][N]) {
    for (int i = 0; i < N; i++) {
        // elementos da matriz U
        for (int k = i; k < N; k++) {
            double soma = 0;
            for (int j = 0; j < i; j++)
                soma += L[i][j] * U[j][k];
            U[i][k] = A[i][k] - soma;
        }
 
        // elementos da matriz L
        for (int k = i; k < N; k++) {
            if (i == k)
                L[i][i] = 1; // diagonal de L é 1
            else {
                double soma = 0;
                for (int j = 0; j < i; j++)
                    soma += L[k][j] * U[j][i];
                L[k][i] = (A[k][i] - soma) / U[i][i];
            }
        }
    }
}
 
// Resolução de Ly = b (substituição para frente)
void forward_substitution(double L[N][N], double b[N], double y[N]) {
    for (int i = 0; i < N; i++) {
        double soma = 0;
        for (int j = 0; j < i; j++)
            soma += L[i][j] * y[j];
        y[i] = (b[i] - soma) / L[i][i];
    }
}
 
// Resolução de Ux = y (substituição para trás)
void backward_substitution(double U[N][N], double y[N], double x[N]) {
    for (int i = N-1; i >= 0; i--) {
        double soma = 0;
        for (int j = i+1; j < N; j++)
            soma += U[i][j] * x[j];
        x[i] = (y[i] - soma) / U[i][i];
    }
}
 
int main() {
    // Matriz A
    double A[N][N] = {
        {1, 2, 3, 0, 0, 0, 0},
        {3, 2, 1, 0, 0, 0, 0},
        {1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 1}
    };
 
    // Vetor b
    double b[N] = {2, 6, 1, 1, 2, 3, 4};
 
    // Matrizes L, U e vetores auxiliares
    double L[N][N] = {0}, U[N][N] = {0};
    double y[N], x[N];
 
    // Decomposição LU
    lu_decomposition(A, L, U);
 
    // Resolve Ly = b
    forward_substitution(L, b, y);
 
    // Resolve Ux = y
    backward_substitution(U, y, x);
 
    // Imprime solução
    printf("Solução do sistema Ax=b:\n");
    for (int i = 0; i < N; i++) {
        printf("x[%d] = %.2f\n", i+1, x[i]);
    }
 
    return 0;
}