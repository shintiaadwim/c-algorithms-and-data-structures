#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define SIZE 100000

void generate(int arr[], int size);
void tampilkan(int arr[], int size);
void menu_search(int data[], int jml);

int sequentialUnsorted(int arr[], int n, int key, double *waktu);
int sequentialSorted(int arr[], int n, int key, double *waktu);
int binary(int arr[], int l, int r, int key, double *waktu);
int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);

int main() {
    int data[SIZE], n;

    printf("Masukkan jumlah data : ");
    scanf("%d", &n);

    if (n > SIZE) {
        printf("Jumlah data tidak boleh lebih dari %d\n", SIZE);
        return 1;
    }

    srand((unsigned)time(NULL));
    generate(data, n);

    menu_search(data, n);
    return 0;
}

void menu_search(int data[], int jml) {
    int pil, key;

    printf("\nMasukkan nilai yang dicari: ");
    scanf("%d", &key);

    double waktu;

    do {
        puts("\n=== MENU SEARCHING ===");
        puts("1. Sequential Search pada unsorted array");
        puts("2. Sequential Search pada sorted array");
        puts("3. Binary Search pada sorted array");
        puts("4. Keluar");
        printf("Masukkan pilihan anda: ");
        scanf("%d", &pil);

        switch (pil) {
            case 1: {
                int idx1 = sequentialUnsorted(data, jml, key, &waktu);
                if (idx1 != -1)
                    printf("Ditemukan di indeks %d\n", idx1);
                else
                    printf("Tidak ditemukan\n");
                printf("Waktu komputasi: %.8f detik\n", waktu);
                break;
            }
            case 2: {
                quickSort(data, 0, jml - 1);
                int idx2 = sequentialSorted(data, jml, key, &waktu);
                if (idx2 != -1)
                    printf("Ditemukan di indeks %d\n", idx2);
                else
                    printf("Tidak ditemukan\n");
                printf("Waktu komputasi: %.8f detik\n", waktu);
                break;
            }
            case 3: {
                quickSort(data, 0, jml - 1);
                int idx = binary(data, 0, jml - 1, key, &waktu);
                if (idx != -1)
                    printf("Ditemukan di indeks %d\n", idx);
                else
                    printf("Tidak ditemukan\n");
                printf("Waktu komputasi: %.8f detik\n", waktu);
                break;
            }
            case 4:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
    } while (pil != 4);
}

void generate(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000;
    }
}

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int sequentialUnsorted(int arr[], int n, int key, double *waktu) {
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    int i = 0;
    int found = 0;

    while (i < n) {
        if (arr[i] == key) {
            found = 1;
            break;
        } else {
            i++;
        }
    }

    QueryPerformanceCounter(&end);
    *waktu = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    return (found) ? i : -1;
}

int sequentialSorted(int arr[], int n, int key, double *waktu) {
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    int i = 0;
    int found = 0;

    while (!found && i < n) {
        if (arr[i] == key) {
            found = 1;
        } else if (arr[i] > key) {
            break;
        } else {
            i++;
        }
    }

    QueryPerformanceCounter(&end);
    *waktu = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
    return (found) ? i : -1;
}

int binary(int arr[], int l, int r, int key, double *waktu) {
    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == key) {
            QueryPerformanceCounter(&end);
            *waktu = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
            return m;
        } else if (key < arr[m]) {
            r = m - 1;
        } else {
            l = m + 1;
        }
    }

    QueryPerformanceCounter(&end);
    *waktu = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart;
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
