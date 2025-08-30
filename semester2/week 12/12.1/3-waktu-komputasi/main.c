#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define SIZE 30000

void generate(int arr[], int size);
void mode_urut(bool *ascending);
void tampilkan(int arr[], int size);

int partition(int arr[], int low, int high, bool ascending);
void quickSort(int arr[], int low, int high, bool ascending);
void mergeSort(int arr[], int l, int r, bool ascending);
void merge(int arr[], int l, int m, int r, bool ascending);
void bubbleSort(int A[], int N, bool ascending);
void shellSort(int data[], int n, bool ascending);
void insertionSort(int arr[], int n, int ascending);
void selectionSort(int arr[], int n, int ascending);

void menu_sort(int data[], int jml, bool ascending);

int main() {
    int data[SIZE], jml;
    bool ascending = true;

    printf("Masukkan jumlah data : ");
    scanf("%d", &jml);
    
    generate(data, jml);
    menu_sort(data, jml, ascending);

    return 0;
}

void generate(int arr[], int size) {
    int i;
    for ( i = 0; i < size; i++) {
        arr[i] = rand() / 1000; 
    }   
}

void mode_urut(bool *ascending) {
    int pil;

    puts("\n=== MODE PENGURUTAN ===");
    puts("1. Ascending");
    puts("2. Descending");
    printf("Masukkan pilihan : ");
    scanf("%d", &pil);

    *ascending = (pil == 1);
}

void menu_sort(int data[], int jml, bool ascending) {
    int metode;
    do {
        puts("\n=== MENU SORTING ===");
        puts("1. Selection");
        puts("2. Insertion");
        puts("3. Bubble");
        puts("4. Shell");
        puts("5. Merge");
        puts("6. Quick");
        puts("7. Keluar");
        printf("Masukkan pilihan metode: ");
        scanf("%d", &metode);

        if (metode == 7) {
            printf("Program keluar...\n");
            break; 
        }

        mode_urut(&ascending);

        int temp[SIZE];
        for (int i = 0; i < jml; i++) {
            temp[i] = data[i];
        }

        switch (metode) {
            case 1:
                selectionSort(temp, jml, ascending);
            break;
            case 2:
                insertionSort(temp, jml, ascending);
                break;
            case 3:
                bubbleSort(temp, jml, ascending);
                break;
            case 4:
                shellSort(temp, jml, ascending);
                break;
            case 5: {
                clock_t start = clock();
                mergeSort(temp, 0, jml - 1, ascending);                        
                clock_t end = clock();
                double waktu = (double)(end - start) / CLOCKS_PER_SEC;
                printf("Waktu komputasi: %.3f detik\n", waktu);
                break;
            }
            case 6: {
                clock_t start = clock();
                quickSort(temp, 0, jml - 1, ascending);        
                clock_t end = clock();
                double waktu = (double)(end - start) / CLOCKS_PER_SEC;
                printf("Waktu komputasi: %.3f detik\n", waktu);
                break;
            }
            case 7:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
            }
    } while (metode != 7);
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
}

void bubbleSort(int A[], int N, bool ascending) {
    clock_t start = clock();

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
    }
    clock_t end = clock();
    double waktu = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Waktu komputasi: %.3f detik\n", waktu);
}

void shellSort(int data[], int n, bool ascending) {
    clock_t start = clock();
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
        jarak /= 2;
    }
    clock_t end = clock();
    double waktu = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Waktu komputasi: %.3f detik\n", waktu);
}

void insertionSort(int arr[], int n, int ascending) {
    clock_t start = clock();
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
    }
    clock_t end = clock();
    double waktu = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Waktu komputasi: %.3f detik\n", waktu);
}

void selectionSort(int arr[], int n, int ascending) {
    clock_t start = clock();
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
    }
    clock_t end = clock();
    double waktu = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Waktu komputasi: %.3f detik\n", waktu);
}

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}