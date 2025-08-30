#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

void tampilkanGanjilGenap(int arr[], int n);
void sort_with_merge(int arr[], int n);
void mergeSort(int arr[], int l, int r, bool ascending);
void merge(int arr[], int l, int m, int r, bool ascending);

int main() {
    int elemen[MAX], arr[MAX], n;

    printf("Masukkan jumlah elemen : ");
    scanf("%d", &n);

    printf("Masukkan %d data array  : ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &elemen[i]);
    }

    for (int i = 0; i < n; i++) {
        arr[i] = elemen[i];
    }

    sort_with_merge(arr, n);
    puts("\nHasil dari pengurutan genap ascending dan ganjil descending adalah");
    tampilkanGanjilGenap(arr, n);

    printf("\n");
    return 0;
}
void sort_with_merge(int arr[], int n) {
    bool ascending = true;
    mergeSort(arr, 0, n - 1, ascending);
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

void tampilkanGanjilGenap(int arr[], int n) {
    for (int dsc = 0; dsc < n; dsc++) {
        if (arr[dsc] % 2 == 0) {
            printf("%d ", arr[dsc]);
        }
    }

    for (int asc = 0; asc < n; asc++) {
        if (arr[asc] % 2 != 0) {
            printf("%d ", arr[asc]);
        }
    }
}