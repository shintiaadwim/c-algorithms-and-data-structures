#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Siswa {
    int nrp;
    char nama[50];
    char nilai;
};

void insertionSort(struct Siswa data[], int jml, int mode);
void selectionSort(struct Siswa data[], int jml, int mode);
void tampilkanSiswa(struct Siswa data[], int jml);
void isiData(struct Siswa data[], int kapasitas, int *jml);
int modeUrut();

int main() {
    struct Siswa Data[10];
    int pil, jumlahSiswa = 0;
    int jumlahInput;
    int mode = 0;

    do {
        printf("\nMENU METODE SORTING\n");
        printf("1. Insertion Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Keluar\n");
        printf("Pilihan anda [1/2/3]: ");
        scanf("%d", &pil);

        mode = modeUrut();

        printf("\nMasukkan jumlah siswa : ");
        scanf("%d", &jumlahInput);

        switch (pil) {
            case 1:
                if (jumlahInput > 0 && jumlahInput <= 10) {
                    jumlahSiswa = 0;
                    isiData(Data, jumlahInput, &jumlahSiswa);
                    insertionSort(Data, jumlahSiswa, mode);
                    tampilkanSiswa(Data, jumlahSiswa);
                } else {
                    printf("Jumlah siswa tidak valid.\n");
                }
                break;
            case 2:
                if (jumlahInput > 0 && jumlahInput <= 10) {
                    jumlahSiswa = 0;
                    isiData(Data, jumlahInput, &jumlahSiswa);
                    selectionSort(Data, jumlahSiswa, mode);
                    tampilkanSiswa(Data, jumlahSiswa);
                } else {
                    printf("Jumlah siswa tidak valid.\n");
                }
                break;
            case 3:
                printf("Program Keluar...\n");
                break;
            default:
                printf("Pilihan tidak valid.\n");
        }
    } while (pil != 3);

    return 0;
}

int modeUrut() {
    int pilihan;
    printf("\nPengurutan yang dipilih:\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Pilihan anda [1/2]: ");
    scanf("%d", &pilihan);
    return pilihan;
}

void insertionSort(struct Siswa data[], int jml, int mode) {
    int i, j;
    struct Siswa key;

    for (i = 1; i < jml; i++) {
        key = data[i];
        j = i - 1;

        if (mode == 1) {
            while (j >= 0 && data[j].nrp > key.nrp) {
                data[j + 1] = data[j];
                j = j - 1;
            }
        }
        if (mode == 2) {
            while (j >= 0 && data[j].nrp < key.nrp) {
                data[j + 1] = data[j];
                j = j - 1;
            }
        }
        data[j + 1] = key;
    }
}

void selectionSort(struct Siswa data[], int jml, int mode) {
    int i, j, minIndex;
    struct Siswa temp;

    for (i = 0; i < jml - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < jml; j++) {
            if (mode == 1) {
                if (data[j].nrp < data[minIndex].nrp) {
                    minIndex = j;
                }
            }
            if (mode == 2) {
                if (data[j].nrp > data[minIndex].nrp) {
                    minIndex = j;
                }
            }
        }
        temp = data[i];
        data[i] = data[minIndex];
        data[minIndex] = temp;
    }
}

void tampilkanSiswa(struct Siswa data[], int jml) {
    printf("\n====== Data Siswa =======\n");
    printf("NRP\t NAMA\t NILAI\n");
    for (int i = 0; i < jml; i++) {
        printf("%d\t %s\t %c\n", data[i].nrp, data[i].nama, data[i].nilai);
    }
    printf("=========================\n");
}

void isiData(struct Siswa data[], int kapasitas, int *jml) {
    printf("Masukkan data siswa sebanyak %d:\n", kapasitas);
    for (int i = 0; i < kapasitas; i++) {
        printf("Data siswa ke-%d:\n", i + 1);
        printf("  NRP\t\t: ");
        scanf("%d", &data[i].nrp);
        printf("  Nama\t\t: ");
        scanf(" %[^\n]s", data[i].nama);
        printf("  Nilai (A-E)\t: ");
        scanf(" %c", &data[i].nilai);
        (*jml)++;
        printf("\n");
    }
}