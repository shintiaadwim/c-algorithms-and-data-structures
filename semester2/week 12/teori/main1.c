#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX 100000

void generate(int array[], int size);
void menu_sort(int array[], int jml);
int partition(int array[], int low, int high);
void quickSort(int array[], int low, int high);
void mergeSort(int array[], int l, int r);
void merge(int array[], int l, int m, int r);
void bubbleSort(int array[], int n);
void shellSort(int array[], int n);
void insertionSort(int array[], int n);
void selectionSort(int array[], int n);

int main() {
    int array[MAX], jml;

    printf("Masukkan jumlah data : ");
    scanf("%d", &jml);
    
    if (jml > MAX) {
        printf("Jumlah data melebihi batas maksimum (%d)\n", MAX);
        return 1;
    }

    generate(array, jml);
    menu_sort(array, jml);

    return 0;
}

void menu_sort(int array[], int jml) {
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

        int temp[MAX];
        for (int i = 0; i < jml; i++) {
            temp[i] = array[i];
        }

        clock_t start, end;
        double waktu;

        switch (metode) {
            case 1:
                start = clock();
                selectionSort(temp, jml);
                end = clock();
            break;
            case 2:
                start = clock();
                insertionSort(temp, jml);
                end = clock();
                break;
            case 3:
                start = clock();
                bubbleSort(temp, jml);
                end = clock();
                break;
            case 4:
                start = clock();
                shellSort(temp, jml);
                end = clock();
                break;
            case 5: {
                start = clock();
                mergeSort(temp, 0, jml - 1);                        
                end = clock();
                break;
            }
            case 6: {
                start = clock();
                quickSort(temp, 0, jml - 1);        
                end = clock();
                break;
            }
            case 7:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
            }

        waktu = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Waktu komputasi: %.3f detik\n", waktu);

    } while (metode != 7);
}

void generate(int array[], int size) {
    int i;

    srand(time(NULL));
    for ( i = 0; i < size; i++) {
        array[i] = rand() / 1000; 
    }   
}

int partition(int array[], int low, int high) {
    int pivot = array[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;
    return i + 1;
}

void quickSort(int array[], int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

void mergeSort(int array[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(array, l, m);
        mergeSort(array, m + 1, r);
        merge(array, l, m, r);
    }
}

void merge(int array[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) L[i] = array[l + i];
    for (int j = 0; j < n2; j++) R[j] = array[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) array[k++] = L[i++];
        else array[k++] = R[j++];
    }
    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];
}

void bubbleSort(int array[], int n) {
    bool did_swap = true;
    for (int i = 0; i < n - 1 && did_swap; i++) {
        did_swap = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                did_swap = true;
            }
        }
    }
}

void shellSort(int array[], int n) {
    int jarak = n / 2;
    while (jarak > 0) {
        for (int i = jarak; i < n; i++) {
            int temp = array[i];
            int j = i;
            while (j >= jarak && array[j - jarak] > temp) {
                array[j] = array[j - jarak];
                j -= jarak;
            }
            array[j] = temp;
        }
        jarak /= 2;
    }
}

void insertionSort(int array[], int n) {
    int i, j, key;
    for (i = 1; i < n; i++) {
        key = array[i];
        j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }

        array[j + 1] = key;
    }
}

void selectionSort(int array[], int n) {
    int i, j, minIndex, temp;
    for (i = 0; i < n - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < n; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            temp = array[i];
            array[i] = array[minIndex];
            array[minIndex] = temp;
        }
    }
}