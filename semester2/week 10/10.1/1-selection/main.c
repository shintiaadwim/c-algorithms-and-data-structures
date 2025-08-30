#include <stdio.h>
#include <stdlib.h>

void selectionSort(int arr[], int n, int ascending, int *perbandingan, int *penukaran);
void printArray(int arr[], int size);

int main() {
    int arrAsc[10];
    int arrDesc[10];
    int n = sizeof(arrAsc) / sizeof(arrAsc[0]);
    int perbandinganAsc = 0, penukaranAsc = 0;
    int perbandinganDesc = 0, penukaranDesc = 0;

    printf("Masukkan elemen acak : ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &arrAsc[i]) != 1) {
            printf("Input tidak valid.\n");
            exit(EXIT_FAILURE);
        }
        arrDesc[i] = arrAsc[i];
    }
    printf("\n");
    selectionSort(arrDesc, n, 0, &perbandinganDesc, &penukaranDesc);
    printf("Hasil akhir descending: ");
    printArray(arrDesc, n);
    printf("Jumlah perbandingan descending: %d\n", perbandinganDesc);
    printf("Jumlah penukaran descending: %d\n", penukaranDesc);
    printf("\n");
    selectionSort(arrAsc, n, 1, &perbandinganAsc, &penukaranAsc);
    printf("Hasil akhir ascending: ");
    printArray(arrAsc, n);
    printf("Jumlah perbandingan ascending: %d\n", perbandinganAsc);
    printf("Jumlah penukaran ascending: %d\n", penukaranAsc);

    return 0;
}

void selectionSort(int arr[], int n, int ascending, int *perbandingan, int *penukaran) {
    int i, j, minIndex, temp;
    *perbandingan = 0;
    *penukaran = 0;
    int langkah = 1;

    for (i = 0; i < n - 1; i++) {
        printf("Array %d : ", langkah++);
        printArray(arr, n);

        minIndex = i;
        for (j = i + 1; j < n; j++) {
            (*perbandingan)++;
            if (ascending) {
                if (arr[j] < arr[minIndex]) {
                    minIndex = j;
                }
            } else {
                if (arr[j] > arr[minIndex]) {
                    minIndex = j;
                } 
            }
        }

        if (minIndex != i) {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            (*penukaran)++;

        }
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

