#include <stdio.h>
#include <stdlib.h>

void insertionSort(int arr[], int n, int ascending, int *perbandingan, int *pergeseran, int *penyisipan);
void printArray(int arr[], int size);

int main() {
    int arrAsc[10];
    int arrDesc[10];
    int n = sizeof(arrAsc) / sizeof(arrAsc[0]);
    int perbandinganAsc = 0, pergeseranAsc = 0, penyisipanAsc = 0;
    int perbandinganDesc = 0, pergeseranDesc = 0, penyisipanDesc = 0;
    
    printf("Masukkan bilangan acak : ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arrAsc[i]) != 1) {
            printf("Input tidak valid.\n");
            exit(EXIT_FAILURE);
        }
    arrDesc[i] = arrAsc[i];
    }
    printf("\n");
    insertionSort(arrDesc, n, 0, &perbandinganDesc, &pergeseranDesc, &penyisipanDesc);
    printf("Hasil bilangan descending : ");
    printArray(arrDesc, n);
    printf("Jumlah perbandingan descending: %d\n", perbandinganDesc);
    printf("Jumlah pergeseran descending: %d\n", pergeseranDesc);
    printf("Jumlah penyisipan descending: %d\n", penyisipanDesc);
    printf("\n");
    insertionSort(arrAsc, n, 1, &perbandinganAsc, &pergeseranAsc, &penyisipanAsc);
    printf("Hasil bilangan ascending nya adalah : ");
    printArray(arrAsc, n);
    printf("Jumlah perbandingan ascending: %d\n", perbandinganAsc);
    printf("Jumlah pergeseran ascending: %d\n", pergeseranAsc);
    printf("Jumlah penyisipan ascending: %d\n", penyisipanAsc);

    return 0;
}

void insertionSort(int arr[], int n, int ascending, int *perbandingan, int *pergeseran, int *penyisipan) {
    int i, j, key;
    *perbandingan = 0;
    *pergeseran = 0;
    *penyisipan = 0;

    for (i = 1; i < n; i++) {
        printf("Array %d : ", i);
        key = arr[i];
        j = i - 1;
        (*penyisipan)++;

        if (ascending) {
            while (j >= 0 && arr[j] > key) {
                (*perbandingan)++;
                arr[j + 1] = arr[j];
                (*pergeseran)++;
                j = j - 1;
            }
        } else {
            while (j >= 0 && arr[j] < key) {
                (*perbandingan)++;
                arr[j + 1] = arr[j];
                (*pergeseran)++;
                j = j - 1;
            }
        }
        arr[j + 1] = key;
        printArray(arr, n);
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}