#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void tampilkan(int arr[], int size);
void find_first_last_position(int arr[], int n, int x, int* first, int* last);
int binary(int arr[], int l, int r, int key);
int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);

int main() {
    int elemen[MAX], arr[MAX], n, key;
    int* first = -1;
    int* last = -1;

    printf("Masukkan jumlah elemen : ");
    scanf("%d", &n);

    printf("Masukkan %d data array  : ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &elemen[i]);
    }

    for (int i = 0; i < n; i++) {
        arr[i] = elemen[i];
    }

    quickSort(arr, 0, n - 1);
    puts("\nHasil : ");
    tampilkan(arr, n);

    printf("\nMasukkan nilai yang dicari : ");
    scanf("%d", &key);

    find_first_last_position(arr, n, key, &first, &last);

    if (first != -1) {
        printf("Ditemukan di indeks %d dan first di %d last di %d\n", key, first, last);

    } else {
        printf("Tidak ditemukan\n");
    }

    printf("\n");
    return 0;
}

void find_first_last_position(int arr[], int n, int x, int* first, int* last) {
    *first = -1;
    *last = -1;

}

int binary(int arr[], int l, int r, int key) {
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) {
            return m;
        } else if (key < arr[m]) {
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return -1;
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

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}
