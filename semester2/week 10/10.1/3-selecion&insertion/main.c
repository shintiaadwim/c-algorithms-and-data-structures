#include <stdio.h>
#include <stdlib.h>

void tampilkan(int arr[], int n);
void insertionSort(int arr[], int n, int ascending);
void selectionSort(int arr[], int n, int ascending);

int main() {
    int arr[10];
    int n = sizeof(arr) / sizeof(arr[0]);
    int pilihanMetode, pilihanArah;
    int arr_copy[n];

    do {
        printf("\nMENU METODE SORTING\n");
        printf("1. Insertion Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Keluar\n");
        printf("Pilihan anda [1/2/3]: ");
        scanf("%d", &pilihanMetode);

        if (pilihanMetode == 1 || pilihanMetode == 2) {
            printf("\nMENU METODE SORTING\n");
            printf("1. Ascending\n");
            printf("2. Descending\n");
            printf("Pilihan anda [1/2]: ");
            scanf("%d", &pilihanArah);

            printf("Masukkan bilangan acak : ");
            for (int i = 0; i < n; i++) {
                if (scanf("%d", &arr[i]) != 1) {
                    printf("Input tidak valid.\n");
                    exit(EXIT_FAILURE);
                }
            }

            printf("\nData sebelum diurutkan: ");
            tampilkan(arr, n);

            for (int i = 0; i < n; i++) {
                arr_copy[i] = arr[i];
            }

            if (pilihanMetode == 1) {
                printf("Menggunakan Insertion Sort:\n");
                insertionSort(arr_copy, n, (pilihanArah == 1));
            } else if (pilihanMetode == 2) {
                printf("Menggunakan Selection Sort:\n");
                selectionSort(arr_copy, n, (pilihanArah == 1));
            }

            printf("Data setelah diurutkan: ");
            tampilkan(arr_copy, n);
        } else if (pilihanMetode == 3) {
            printf("\nProgram Keluar..\n");
        } else {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }

    } while (pilihanMetode != 3);

    return 0;
}

void insertionSort(int arr[], int n, int ascending) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        printf("Array %d : ", i);
        key = arr[i];
        j = i - 1;

        if (ascending) {
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j = j - 1;
            }
        } else {
            while (j >= 0 && arr[j] < key) {
                arr[j + 1] = arr[j];
                j = j - 1;
            }
        }
        arr[j + 1] = key;
        tampilkan(arr, n);
    }
}

void selectionSort(int arr[], int n, int ascending) {
    int i, j, minIndex, temp;
    int langkah = 1;

    for (i = 0; i < n - 1; i++) {
        printf("Array %d : ", langkah++);
        tampilkan(arr, n);

        minIndex = i;
        for (j = i + 1; j < n; j++) {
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
        }
    }
}

void tampilkan(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}