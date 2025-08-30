#include <stdio.h>
#include <string.h>

typedef struct {
    int d, m, y;
} Date;

typedef struct {
    char name[30];
    char gender[2];
    float gaji;
    Date bday;
} Pegawai;

int main() {
    int n;
    printf("\nDATA PEGAWAI\n");

    printf("Berapa jumlah pegawai : ");
    scanf("%d", &n);
    
    Pegawai pegawai[n];
    inputPegawai(pegawai, n);
    tampilPegawai(pegawai, n);

    return 0;
}

void inputPegawai(Pegawai emp[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nPegawai ke-%d\n", i + 1);

        printf("Nama Pegawai              : ");
        getchar();
        fgets(emp[i].name, sizeof(emp[i].name), stdin);
        emp[i].name[strcspn(emp[i].name, "\n")] = 0;

        printf("Tanggal Lahir (dd-mm-yy)  : ");
        scanf("%d-%d-%d", &emp[i].bday.d, &emp[i].bday.m, &emp[i].bday.y);  

        printf("Jenis Kelamin (L/P)       : ");
        scanf("%s", emp[i].gender);

        printf("Gaji                      : ");
        scanf("%f", &emp[i].gaji);
    }
}

void tampilPegawai(Pegawai emp[], int jml) {
    printf("\nData pegawai yang telah dinputkan\n");
    
    for (int i = 0; i < jml; i++) {
        printf("\nNo ID         : %d\n", i + 1);
        printf("Nama          : %s\n", emp[i].name);
        printf("Tgl Lahir     : %d-%d-%d\n", emp[i].bday.d, emp[i].bday.m, emp[i].bday.y);
        printf("Jenis Kelamin : %s\n", emp[i].gender);
        printf("Gaji/bln      : Rp. %.2f\n", emp[i].gaji);
    }
}


