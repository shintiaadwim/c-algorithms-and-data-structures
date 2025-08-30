#include <stdio.h>
#include <string.h>

typedef struct {
    int no;
    char nama[50];
    int nilai;
} Siswa;

void tampilkanSiswa(Siswa data[], int jml);
int modeUrut();
int kriteriaUrut();
void swapSiswa(Siswa *a, Siswa *b);
int bandingkan(Siswa a, Siswa b, int kriteria, int ascending);
void menuSort(Siswa data[], int jml);

void insertionSort(Siswa arr[], int n, int ascending, int kriteria);
void selectionSort(Siswa arr[], int n, int ascending, int kriteria);
void bubbleSort(Siswa arr[], int n, int ascending, int kriteria);
void shellSort(Siswa arr[], int n, int ascending, int kriteria);

int partition(Siswa arr[], int low, int high, int ascending, int kriteria);
void quickSort(Siswa arr[], int low, int high, int ascending, int kriteria);
void mergeSort(Siswa arr[], int l, int r, int ascending, int kriteria);
void merge(Siswa arr[], int l, int m, int r, int ascending, int kriteria);


int main() {
    int jml;
    Siswa data[100];

    printf("Masukkan jumlah data: ");
    scanf("%d", &jml);

    for (int i = 0; i < jml; i++) {
        printf("Data ke-%d:\n", i + 1);
        printf("No    : ");
        scanf("%d", &data[i].no);
        printf("Nama  : ");
        scanf(" %[^\n]", data[i].nama);
        printf("Nilai : ");
        scanf("%d", &data[i].nilai);
        printf("\n");
    }
    menuSort(data, jml);

    return 0;
}

void menuSort(Siswa data[], int jml) {
    int pil, ascending, kriteria;

    do {
        puts("\nMENU METODE SORTING");
        puts("1. Insertion Sort");
        puts("2. Selection Sort");
        puts("3. Bubble Sort");
        puts("4. Shell Sort");
        puts("5. Quick Sort Rekursif");
        puts("6. Merge Sort Rekursif");
        puts("7. Keluar");
        printf("Pilihan anda [1-6]: ");
        scanf("%d", &pil);

        if (pil == 7) {
            printf("Program Keluar...\n");
            break;
        }

        ascending = modeUrut();
        kriteria = kriteriaUrut();

        switch (pil) {
            case 1:
                insertionSort(data, jml, ascending, kriteria);
                break;
            case 2:
                selectionSort(data, jml, ascending, kriteria);
                break;
            case 3:
                bubbleSort(data, jml, ascending, kriteria);
                break;
            case 4:
                shellSort(data, jml, ascending, kriteria);
                break;
            case 5:
                quickSort(data, 0, jml - 1, ascending, kriteria);
                break;
            case 6:
                mergeSort(data, 0, jml - 1, ascending, kriteria);
                break;
            default:
                printf("Pilihan salah\n");
        }
        tampilkanSiswa(data, jml);
    } while (1);
}

int modeUrut() {
    int pil;
    puts("\nPengurutan yang dipilih:");
    puts("1. Ascending");
    puts("2. Descending");
    printf("Pilihan anda [1/2]: ");
    scanf("%d", &pil);
    return (pil == 1);
}

int kriteriaUrut() {
    int pil;
    puts("\nPengurutan berdasarkan:");
    puts("1. No");
    puts("2. Nama");
    puts("3. Nilai");
    printf("Pilihan anda [1/2/3]: ");
    scanf("%d", &pil);
    return pil;
}

void swapSiswa(Siswa *a, Siswa *b) {
    Siswa temp = *a;
    *a = *b;
    *b = temp;
}

int bandingkan(Siswa a, Siswa b, int kriteria, int ascending) {
    int hasil;
    switch (kriteria) {
        case 1: hasil = a.no - b.no; break;
        case 2: hasil = strcmp(a.nama, b.nama); break;
        case 3: hasil = a.nilai - b.nilai; break;
        default: hasil = 0;
    }
    return ascending ? hasil > 0 : hasil < 0;
}

void insertionSort(Siswa arr[], int n, int ascending, int kriteria) {
    for (int i = 1; i < n; i++) {
        Siswa key = arr[i];
        int j = i - 1;
        while (j >= 0 && bandingkan(arr[j], key, kriteria, ascending)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(Siswa arr[], int n, int ascending, int kriteria) {
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++) {
            if (bandingkan(arr[idx], arr[j], kriteria, ascending)) {
                idx = j;
            }
        }
        if (idx != i) swapSiswa(&arr[i], &arr[idx]);
    }
}

void bubbleSort(Siswa arr[], int n, int ascending, int kriteria) {
    int did_swap;
    for (int i = 0; i < n - 1; i++) {
        did_swap = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (bandingkan(arr[j], arr[j + 1], kriteria, ascending)) {
                swapSiswa(&arr[j], &arr[j + 1]);
                did_swap = 1;
            }
        }
        if (!did_swap) break;
    }
}

void shellSort(Siswa arr[], int n, int ascending, int kriteria) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            Siswa temp = arr[i];
            int j = i;
            while (j >= gap && bandingkan(arr[j - gap], temp, kriteria, ascending)) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

int partition(Siswa arr[], int low, int high, int ascending, int kriteria) {
    Siswa pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (!bandingkan(arr[j], pivot, kriteria, ascending)) {
            i++;
            swapSiswa(&arr[i], &arr[j]);
        }
    }
    swapSiswa(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Siswa arr[], int low, int high, int ascending, int kriteria) {
    if (low < high) {
        int pi = partition(arr, low, high, ascending, kriteria);
        quickSort(arr, low, pi - 1, ascending, kriteria);
        quickSort(arr, pi + 1, high, ascending, kriteria);
    }
}

void mergeSort(Siswa arr[], int l, int r, int ascending, int kriteria) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m, ascending, kriteria);
        mergeSort(arr, m + 1, r, ascending, kriteria);
        merge(arr, l, m, r, ascending, kriteria);
    }
}

void merge(Siswa arr[], int l, int m, int r, int ascending, int kriteria) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Siswa L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (!bandingkan(R[j], L[i], kriteria, ascending)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void tampilkanSiswa(Siswa data[], int jml) {
    puts("=========================================");
    puts("No\t\tNama\t\tNilai");
    puts("=========================================");
    for (int i = 0; i < jml; i++) {
        printf("%d\t\t%s\t\t%d\n", data[i].no, data[i].nama, data[i].nilai);
    }
    puts("=========================================");
}
