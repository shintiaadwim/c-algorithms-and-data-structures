#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define SIZE 25000

void generate(int arr[], int size);
void mode_urut(bool *ascending);

int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);
void mergeSort(int arr[], int l, int r);
void merge(int arr[], int l, int m, int r);
void bubbleSort(int A[], int N);
void shellSort(int data[], int n);
void insertionSort(int arr[], int n);
void selectionSort(int arr[], int n);

int main() {
    int data[SIZE], jml;
    char jwb;
    
    do {
        printf("Masukkan jumlah data : ");
        scanf("%d", &jml);
        
        generate(data, jml);
    
        int dataSelection[SIZE], dataInsertion[SIZE], dataBubble[SIZE], dataShell[SIZE], dataMerge[SIZE], dataQuick[SIZE];
        for (int i = 0; i < jml; i++) {
            dataSelection[i] = data[i];
            dataInsertion[i] = data[i];
            dataBubble[i] = data[i];
            dataShell[i] = data[i];
            dataMerge[i] = data[i];
            dataQuick[i] = data[i];
        }
    
        clock_t start, end;
        double waktu;
    
        // Selection Sort
        start = clock();
        selectionSort(dataSelection, jml);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Selection Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);
    
        // Insertion Sort
        start = clock();
        insertionSort(dataInsertion, jml);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Insertion Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);
    
        // Bubble Sort
        start = clock();
        bubbleSort(dataBubble, jml);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Bubble Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);
    
        // Shell Sort
        start = clock();
        shellSort(dataShell, jml);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Shell Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);
    
        // Merge Sort
        start = clock();
        mergeSort(dataMerge, 0, jml - 1);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Merge Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);
    
        // Quick Sort
        start = clock();
        quickSort(dataQuick, 0, jml - 1);
        end = clock();
        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Quick Sort:\nWaktu komputasi: %.3f detik\n\n", waktu);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
        printf("\n");
    } while(jwb == 'y' || jwb == 'Y');

    puts("Program Keluar...");
    return 0;
}

void generate(int arr[], int size) {
    int i;

    srand(time(NULL));
    for ( i = 0; i < size; i++) {
        arr[i] = rand() / 1000; 
    }   
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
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

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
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

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void bubbleSort(int A[], int N) {
    bool did_swap = true;
    for (int i = 0; i < N - 1 && did_swap; i++) {
        did_swap = false;
        for (int j = 0; j < N - i - 1; j++) {
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
                did_swap = true;
            }
        }
    }
}

void shellSort(int data[], int n) {
    int jarak = n / 2;
    while (jarak > 0) {
        for (int i = jarak; i < n; i++) {
            int temp = data[i];
            int j = i;
            while (j >= jarak && data[j - jarak] > temp) {
                data[j] = data[j - jarak];
                j -= jarak;
            }
            data[j] = temp;
        }
        jarak /= 2;
    }
}

void insertionSort(int arr[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }

        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
    int i, j, minIndex, temp;
    for (i = 0; i < n - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}