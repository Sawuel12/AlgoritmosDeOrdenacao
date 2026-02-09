#include <stdio.h>
#include <stdlib.h>
#include <time.h> 

#define TAMANHO_TESTE 10000 

void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void copiarVetor(int original[], int copia[], int n) {
    for (int i = 0; i < n; i++) {
        copia[i] = original[i];
    }
}

void imprimirArray(int arr[], int n) {
    int i;
    int limite = (n > 20) ? 20 : n; 
    
    for (i = 0; i < limite; i++) {
        printf("%d ", arr[i]);
    }
    if (n > 20) {
        printf("... (e mais %d elementos)", n - 20);
    }
    printf("\n");
}

void insertionSort(int arr[], int n) {
    int i, chave, j;
    for (i = 1; i < n; i++) {
        chave = arr[i]; 
        j = i - 1;

        while (j >= 0 && arr[j] > chave) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = chave; 
    }
}

void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0; j = 0; k = l; 
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++; k++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++; k++;
    }
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int main() {
    int anos_publicacao_original[] = {2005, 1998, 2010, 1985, 2022, 1970, 2015, 2001, 1990, 2008, 2025, 1846};
    int n_display = sizeof(anos_publicacao_original) / sizeof(anos_publicacao_original[0]);
    int vetor_insertion_display[n_display];

    copiarVetor(anos_publicacao_original, vetor_insertion_display, n_display);

    printf("VETOR ORIGINAL:\n");
    imprimirArray(anos_publicacao_original, n_display);
    printf("----------------------------------------\n");

    printf("RESULTADO INSERTION SORT:\n");
    insertionSort(vetor_insertion_display, n_display);
    imprimirArray(vetor_insertion_display, n_display);
    printf("----------------------------------------\n");

    int vetor_merge_display[n_display];
    copiarVetor(anos_publicacao_original, vetor_merge_display, n_display);

    printf("RESULTADO MERGE SORT:\n");
    mergeSort(vetor_merge_display, 0, n_display - 1);
    imprimirArray(vetor_merge_display, n_display);
    printf("----------------------------------------\n");

    // FIZ ESSE TESTE COM UM VETOR GRANDE PQ NO TESTE COM OS VETORES QUE EU CRIEI ACIMA
    // DEU PRATICAMENTE O MESMO TEMPO DE EXECUÇÃO

    printf("\n==== TEMPO (TESTE COM %d ELEMENTOS) ====\n", TAMANHO_TESTE);

    int *dados_originais = (int *)malloc(TAMANHO_TESTE * sizeof(int));
    int *dados_insertion = (int *)malloc(TAMANHO_TESTE * sizeof(int));
    int *dados_merge = (int *)malloc(TAMANHO_TESTE * sizeof(int));

    srand(time(NULL)); 
    for (int i = 0; i < TAMANHO_TESTE; i++) {
        dados_originais[i] = rand() % 5000; 
    }

    copiarVetor(dados_originais, dados_insertion, TAMANHO_TESTE);
    copiarVetor(dados_originais, dados_merge, TAMANHO_TESTE);

    clock_t inicio, fim;
    double tempo_gasto;

    inicio = clock();
    insertionSort(dados_insertion, TAMANHO_TESTE);
    fim = clock();

    tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;
    printf("Tempo Insertion Sort: %.6f segundos\n", tempo_gasto);

    inicio = clock();
    mergeSort(dados_merge, 0, TAMANHO_TESTE - 1);
    fim = clock();

    tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;
    printf("Tempo Merge Sort:     %.6f segundos\n", tempo_gasto);

    free(dados_originais);
    free(dados_insertion);
    free(dados_merge);

    return 0;
}