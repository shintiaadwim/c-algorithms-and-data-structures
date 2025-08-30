#include <stdio.h>
#include <string.h>

typedef struct {
    char nama[100];
    int tugas, uts, uas;
    float nilai_akhir;
    char grade;
} Mhs;

typedef struct {
    char nama[100];
    float nilai;
} Maks;

char hasilGrade(float nilai_akhir) {
    if (nilai_akhir >= 80)  return 'A';
    else if (nilai_akhir >= 70) return 'B';
    else if (nilai_akhir >= 60) return 'C';
    else if (nilai_akhir >= 50) return 'D';
    else return 'E';
}

void input(Mhs *mhs, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nMahasiswa ke-%d\n", i + 1);

        printf("Nama Mahasiswa : ");
        scanf("%s", &mhs[i].nama);
        printf("Nilai Tugas    : ");
        scanf("%d", &mhs[i].tugas);
        printf("Nilai UTS      : ");
        scanf("%d", &mhs[i].uts);
        printf("Nilai UAS      : ");
        scanf("%d", &mhs[i].uas);

        mhs[i].nilai_akhir = 0.2 * mhs[i].tugas + 0.4 * mhs[i].uts + 0.4 * mhs[i].uas;
        mhs[i].grade = hasilGrade(mhs[i].nilai_akhir);
    }
}

void tampilDaftarNilai(Mhs *mhs, int n){
    printf("\nDAFTAR NILAI\n");
    printf("KONSEP PEMROGRAMAN\n");
    printf("=========================================================\n");
    printf("No  Nama Mahasiswa    Tugas  UTS  UAS  Akhir   Grade\n");
    printf("=========================================================\n");
    for (int i = 0; i < n; i++)
    {
        printf("%-3d %-15s %5d %5d %5d %6.2f %5c\n", i + 1, mhs[i].nama, mhs[i].tugas, mhs[i].uts, mhs[i].uas, mhs[i].nilai_akhir, mhs[i].grade);
    }
    printf("=========================================================\n");

    printf("Total Mahasiswa = %d\n", n);
}


Maks nilaiTertinggi(Mhs *mhs, int n) {
    Maks maks;
    maks.nilai = 0;
    for (int i = 0; i < n; i++) {
        if (mhs[i].nilai_akhir > maks.nilai) {
            maks.nilai = mhs[i].nilai_akhir;
            strcpy(maks.nama, mhs[i].nama);
        }
    }
    return maks;
}   

int main() {
    int n;
    printf("HASIL PERHITUNGAN NILAI");
    printf("\nMATA KULIAH KONSEP PEMROGRAMAN\n");

    printf("\nMASUKKAN DATA MAHASISWA\n");

    printf("Berapa jumlah mahasiswa : ");
    scanf("%d", &n);

    Mhs mhs[n];
    input(mhs, n);
    tampilDaftarNilai(mhs, n);

    printf("\n");   

    Maks maks = nilaiTertinggi(mhs, n);
    printf("Nilai tertinggi\n");
    printf("Nama   : %s\n", maks.nama);
    printf("Nilai  : %.2f\n", maks.nilai);

    return 0;
}
