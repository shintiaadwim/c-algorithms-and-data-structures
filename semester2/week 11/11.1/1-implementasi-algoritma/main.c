#include <stdio.h>
#include <stdbool.h>

void bubbleSort(int A[], int N);
void shellSort(int data[], int n);
void tampilkan(int arr[], int size);

int main() {
    int data1[10] = {9, 1, 2, 5, 6, 4, 8, 3, 7, 10};
    int data2[10];

    printf("10 Elemen : ");
    tampilkan(data1, 10);

    for (int i = 0; i < 10; i++) {
        data2[i] = data1[i];
    }
    bubbleSort(data2, 10);

    for (int i = 0; i < 10; i++) {
        data2[i] = data1[i];
    } 
    shellSort(data2, 10);

    return 0;
}

void tampilkan(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void bubbleSort(int A[], int N) {
    bool did_swap = true;
    int C = 0, S = 0, M = 0;

    puts("\n==== BUBBLE SORT ====");
    for (int i = 0; i < N - 1 && did_swap; i++) {
        did_swap = false;
        for (int j = 0; j < N - i - 1; j++) {
            C++;
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
                did_swap = true;
                S++;
                M += 3;
            }
        }
        printf("Iterasi %d: ", i + 1);
        tampilkan(A, N);
    }

    printf("Total Comparison (C) = %d\n", C);
    printf("Total Swapping   (S) = %d\n", S);
    printf("Total Movement   (M) = %d\n", M);
}

void shellSort(int data[], int n) {
    int jarak = n / 2;
    int C = 0, S = 0, M = 0;
    int iterasi = 1;

    puts("\n==== SHELL SORT ====");
    while (jarak > 0) {
        for (int i = jarak; i < n; i++) {
            int temp = data[i];
            int j = i;
            while (j >= jarak && data[j - jarak] > temp) {
                C++;
                data[j] = data[j - jarak];
                j -= jarak;
                M++;
            }
            if (j != i) {
                data[j] = temp;
                M++;
                S++;
            } else {
                C++; 
            }

            printf("Iterasi %d (jarak %d): ", iterasi++, jarak);
            tampilkan(data, n);
        }
        jarak /= 2;
    }

    printf("Total Comparison (C) = %d\n", C);
    printf("Total Swapping   (S) = %d\n", S);
    printf("Total Movement   (M) = %d\n", M);
}
