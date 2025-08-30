#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

void tampilkan(int arr[], int size);
int partition(int arr[], int low, int high, bool ascending);
void quickSort(int arr[], int low, int high, bool ascending);
void mergeSort(int arr[], int l, int r, bool ascending);
void merge(int arr[], int l, int m, int r, bool ascending);
void bubbleSort(int A[], int N, bool ascending);
void shellSort(int data[], int n, bool ascending);
void insertionSort(int arr[], int n, int ascending);
void selectionSort(int arr[], int n, int ascending);

int main() {
    int elemen[MAX], n;
    bool ascending = true;

    printf("Masukkan jumlah elemen : ");
    scanf("%d", &n);

    printf("Masukkan %d data array : ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &elemen[i]);
    }

    int arr1[MAX], arr2[MAX], arr3[MAX], arr4[MAX], arr5[MAX], arr6[MAX];
    for (int i = 0; i < n; i++) {
        arr1[i] = arr2[i] = arr3[i] = arr4[i] = arr5[i] = arr6[i] = elemen[i];
    }

    printf("\nData sebelum diurutkan:\n");
    tampilkan(elemen, n);

    puts("\n=== SELECTION ===");
    puts("Proses :");
    selectionSort(arr1, n, ascending);
    puts("Hasil :");
    tampilkan(arr1, n);
    
    puts("\n=== INSERTTION ===");
    puts("Proses :");
    insertionSort(arr2, n, ascending);
    puts("Hasil :");
    tampilkan(arr2, n);

    puts("\n=== BUBBLE ===");
    puts("Proses :");
    bubbleSort(arr3, n, ascending);
    puts("Hasil :");
    tampilkan(arr3, n);

    puts("\n=== SHELL ===");
    puts("Proses :");
    shellSort(arr4, n, ascending);
    puts("Hasil :");
    tampilkan(arr4, n);

    puts("\n=== MERGE ===");
    puts("Proses :");
    mergeSort(arr5, 0, n - 1, ascending);
    puts("Hasil :");
    tampilkan(arr5, n);

    puts("\n=== QUICK ===");
    puts("Proses :");
    quickSort(arr6, 0, n - 1, ascending);
    puts("Hasil :");
    tampilkan(arr6, n);

    return 0;
}

int partition(int arr[], int low, int high, bool ascending) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if ((ascending && arr[j] < pivot) || (!ascending && arr[j] > pivot)) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quickSort(int arr[], int low, int high, bool ascending) {
    if (low < high) {
        int pi = partition(arr, low, high, ascending);
        quickSort(arr, low, pi - 1, ascending);
        quickSort(arr, pi + 1, high, ascending);

        tampilkan(arr, high + 1);
    }
}

void mergeSort(int arr[], int l, int r, bool ascending) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m, ascending);
        mergeSort(arr, m + 1, r, ascending);
        merge(arr, l, m, r, ascending);
    }
}

void merge(int arr[], int l, int m, int r, bool ascending) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if ((ascending && L[i] <= R[j]) || (!ascending && L[i] >= R[j])) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    tampilkan(arr, r + 1);
}


void shellSort(int data[], int n, bool ascending) {
    int jarak = n / 2;
    while (jarak > 0) {
        for (int i = jarak; i < n; i++) {
            int temp = data[i];
            int j = i;
            while (j >= jarak && 
                ((ascending && data[j - jarak] > temp) || (!ascending && data[j - jarak] < temp))) {
                data[j] = data[j - jarak];
                j -= jarak;
            }
            data[j] = temp;
        }
        tampilkan(data, n);
        jarak /= 2;
    }
}

void bubbleSort(int A[], int N, bool ascending) {
    bool did_swap = true;
    for (int i = 0; i < N - 1 && did_swap; i++) {
        did_swap = false;
        for (int j = 0; j < N - i - 1; j++) {
            if ((ascending && A[j] > A[j + 1]) || (!ascending && A[j] < A[j + 1])) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
                did_swap = true;
            }
        }
        tampilkan(A, N);
    }
}

void insertionSort(int arr[], int n, int ascending) {
    int i, j, key;
    for (i = 1; i < n; i++) {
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
    for (i = 0; i < n - 1; i++) {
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
        tampilkan(arr, n);
    }
}

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}