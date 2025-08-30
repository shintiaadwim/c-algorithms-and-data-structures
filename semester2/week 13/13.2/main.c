#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define SIZE 100000

typedef struct {
    int no;
    char nama[50];
    int nilai;
} Siswa;

void tampilkanSiswa(Siswa data[], int jml);
void menuSearching(Siswa data[], int jml);
void quickSort(Siswa data[], int low, int high);
int partition(Siswa data[], int low, int high);
int sequentialSearchNo(Siswa data[], int n, int key);
int sequentialSearchNama(Siswa data[], int n, char key[]);
int binarySearch(Siswa data[], int l, int r, int key);

int main() {
    int jml;
    Siswa data[100];

    printf("SEARCHING - DATA STRUCT\n");
    printf("Berapa jumlah data: ");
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
    menuSearching(data, jml);

    return 0;
}

void menuSearching(Siswa data[], int jml) {
    int pilihan;

    do {
        puts("\n=== MENU METODE SEARCHING ===");
        puts("1. Tampilkan Data");
        puts("2. Sequential Search");
        puts("3. Binary Search");
        puts("4. Keluar");
        printf("Pilihan anda [1/2/3/4]: ");
        scanf("%d", &pilihan);

        if (pilihan == 1) {
            int bentuk;
            puts("\nBENTUK DATA");
            puts("1. Tidak Terurut");
            puts("2. Terurut Berdasarkan No");
            printf("Pilihan anda [1/2]: ");
            scanf("%d", &bentuk);
            if (bentuk == 2) {
                quickSort(data, 0, jml - 1);
            }
            tampilkanSiswa(data, jml);

        } else if (pilihan == 2 || pilihan == 3) {
            int tipeCari;
            puts("\nPENCARIAN BERDASARKAN");
            puts("1. No");
            puts("2. Nama");
            printf("Pilihan anda [1/2]: ");
            scanf("%d", &tipeCari);

            int hasil;

            if (tipeCari == 1) {
                int key;
                printf("Masukkan No yang dicari: ");
                scanf("%d", &key);
                if (pilihan == 2) {
                    hasil = sequentialSearchNo(data, jml, key);
                } else {
                    quickSort(data, 0, jml - 1);
                    hasil = binarySearch(data, 0, jml - 1, key);
                }
            } else {
                char key[50];
                printf("Masukkan Nama yang dicari: ");
                scanf(" %[^\n]", key);
                if (pilihan == 2) {
                    hasil = sequentialSearchNama(data, jml, key);
                } else {
                    printf("Binary Search untuk Nama belum tersedia!\n");
                    continue;
                }
            }

            if (hasil != -1) {
                printf("Data ditemukan di indeks ke-%d\n", hasil);
                printf("No    : %d\n", data[hasil].no);
                printf("Nama  : %s\n", data[hasil].nama);
                printf("Nilai : %d\n", data[hasil].nilai);
            } else {
                printf("Data tidak ditemukan.\n");
            }
        } else if (pilihan != 4) {
            printf("Pilihan tidak valid!\n");
        }
    } while (pilihan != 4);

    printf("Program selesai.\n");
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

int partition(Siswa data[], int low, int high) {
    int pivot = data[high].no;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (data[j].no < pivot) {
            i++;
            Siswa temp = data[i];
            data[i] = data[j];
            data[j] = temp;
        }
    }

    Siswa temp = data[i + 1];
    data[i + 1] = data[high];
    data[high] = temp;

    return i + 1;
}

void quickSort(Siswa data[], int low, int high) {
    if (low < high) {
        int pi = partition(data, low, high);
        quickSort(data, low, pi - 1);
        quickSort(data, pi + 1, high);
    }
}

int sequentialSearchNo(Siswa data[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (data[i].no == key) {
            return i;
        }
    }
    return -1;
}

int sequentialSearchNama(Siswa data[], int n, char key[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(data[i].nama, key) == 0) {
            return i;
        }
    }
    return -1;
}

int binarySearch(Siswa data[], int l, int r, int key) {
    while (l <= r) {
        int mid = (l + r) / 2;
        if (data[mid].no == key) {
            return mid;
        } else if (key < data[mid].no) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return -1;
}