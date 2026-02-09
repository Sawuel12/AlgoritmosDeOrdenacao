#include <stdio.h>
#include <stdbool.h>

void trocar(float *a, float *b) {
    float temp = *a;
    *a = *b;
    *b = temp;
}

void imprimirArray(float arr[], int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        printf("%.1f ", arr[i]);
    }
    printf("\n");
}

void bubbleSortDecrescente(float arr[], int n) {
    int i, j;
    bool trocou; 

    for (i = 0; i < n - 1; i++) {
        trocou = false;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                trocar(&arr[j], &arr[j + 1]);
                trocou = true; 
            }
        }
        
        if (trocou == false)
            break; 
            
        printf("Passagem %d: ", i + 1);
        imprimirArray(arr, n);
    }
}

int main() {
    float notas[] = {7.5, 9.0, 6.0, 8.5, 5.0, 10.0};
    int n = sizeof(notas) / sizeof(notas[0]);

    printf("Notas originais: ");
    imprimirArray(notas, n);
    printf("----------------------------------------\n");

    printf("Iniciando Bubble Sort (ordem decrescente):\n");
    bubbleSortDecrescente(notas, n);

    printf("----------------------------------------\n");
    printf("Notas finais ordenadas: ");
    imprimirArray(notas, n);

    return 0;
}