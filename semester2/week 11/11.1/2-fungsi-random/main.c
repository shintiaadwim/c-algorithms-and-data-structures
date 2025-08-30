#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 20000

void generate(int arr[], int size);
void mode_urut(bool *ascending);
void bubbleSort(int A[], int N, bool ascending);
void shellSort(int data[], int n, bool ascending);
void tampilkan(int arr[], int size);

int main() {
    int data[SIZE], jml;

    printf("Masukkan jumlah data : ");
    scanf("%d", &jml);
    
    generate(data, jml);
    bool ascending;
    mode_urut(&ascending);

    clock_t start = clock();
    bubbleSort(data, jml, ascending);
    // shellSort(data, jml, ascending);
    clock_t end = clock();

    double waktu = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Waktu komputasi: %.3f detik\n", waktu);

    return 0;
}

void generate(int arr[], int size) {
    int i;

    srand(time(NULL));
    for ( i = 0; i < size; i++) {
        arr[i] = rand() / 1000; 
    }   
}

void mode_urut(bool *ascending) {
    int pil;

    puts("=== MODE PENGURUTAN ===");
    puts("1. Ascending");
    puts("2. Descending");
    printf("Masukkan pilihan : ");
    scanf("%d", &pil);

    *ascending = (pil == 1);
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
    }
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
        jarak /= 2;
    }
}

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}