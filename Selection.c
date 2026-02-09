#include <stdio.h>

void trocar(float *a, float *b) {
    float temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSortDecrescente(float arr[], int n) {
    int i, j, max_idx;

    for (i = 0; i < n - 1; i++) {
        max_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] > arr[max_idx]) {
                max_idx = j;
            }
        }

        trocar(&arr[max_idx], &arr[i]);
    }
}

void imprimirArray(float arr[], int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

int main() {
    float pesos[] = {150.75, 89.90, 210.50, 45.30, 185.00};
    int n = sizeof(pesos) / sizeof(pesos[0]);

    printf("Pesos originais das cargas: \n");
    imprimirArray(pesos, n);

    selectionSortDecrescente(pesos, n);

    printf("\nPesos ordenados: \n");
    imprimirArray(pesos, n);

    return 0;
}