#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct siswa Node;
struct siswa {
    int no;
    char nama[20];
    float nilai;
    Node *next;
};
Node *head = NULL, *p, *baca, *cetak, *cari, *bef, *pbef, *hapus, *phapus;

void alokasi();
void tampil();
void menu();

void tambahUrut();
void cariData();
void hapusData();
void bebaskan(Node *);
void ratarataKelas();

int main() {
    menu();
    return 0;
}

void menu() {
    int pil;
    do {
        puts("MENU UTAMA :");
        puts("1. Penambahan secara terurut");
        puts("2. Pencarian data");
        puts("3. Penghapusan data tertentu");
        puts("4. Nilai rata-rata kelas");
        puts("5. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
        case 1:
            alokasi();
            tambahUrut();
            tampil();
            break;
        case 2:
            cariData();
            tampil();
            break;
        case 3:
            hapusData();
            tampil();
            break;
        case 4:
            ratarataKelas();
            tampil();
            break;
        case 5:
            printf("Program keluar...\n");
            break;
        default:
            printf("Pilihan salah\n");
        }
    } while (pil != 5);
}

void tampil() {
    puts("\nData yang telah diinputkan: ");
    printf("No\t Nama\t Nilai \n");
    
    cetak = head;
    while(cetak != NULL) {
        printf("%d\t %s\t %.0f\n ", cetak->no, cetak->nama, cetak->nilai);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi() {
    int no;
    char nama[20];
    float nilai;

    printf("\nMasukkan data siswa :\n");
    printf("No    : ");
    scanf("%d", &no);
    printf("Nama  : ");
    scanf("%s", nama);
    printf("Nilai : ");
    scanf("%f", &nilai);
    
    p = (Node *) malloc(sizeof(Node));
    if(p == NULL) {
        puts("Alokasi gagal\n");
        exit(1);
    } else {
        p->no = no;
        strcpy(p->nama, nama);
        p->nilai = nilai;
        p->next = NULL;
    }
}

void tambahUrut() {
    if(head == NULL) {
        head = p; 
        return;
    }
    bef = head;
    while(bef != NULL && bef->no < p->no) {
        pbef = bef;
        bef = bef->next;
    }
    if(head == bef) {
        p->next = head;
        head = p;
        return;
    } 
    if (bef == NULL) {
        pbef->next = p;
        return;
    } 
    
    p->next = bef;
    pbef->next = p;
    
}

void cariData() {
    int key, ketemu = 0, tambah = 0;

    printf("Node berisi nomer berapa yang dicari? : ");
    scanf("%d", &key);

    cari = head;
    while(cari != NULL){
        if(cari->no == key){
            ketemu = 1;
            tambah++;
        }
        cari = cari->next; 
    }

    if (ketemu == 0) {
        printf("Data %d tidak dalam linked list\n", key);
    } else {
        printf("Data %d ketemu sebanyak %d kali\n", key, tambah);
    }
}

void hapusData() {
    int key;

    printf("Node berisi nomer berapa yang akan dihapus? : ");
    scanf("%d", &key);

    if (head == NULL) {
        printf("Linked list kosong\n");
        return;
    }

    hapus = head;
    phapus = NULL;

    if (hapus->no == key) {
        head = hapus->next;
        printf("Menghapus node dengan nomer %d dari list\n", key);
        bebaskan(hapus);
        return;
    }

    while (hapus != NULL && hapus->no != key) {
        phapus = hapus;
        hapus = hapus->next;
    }

    if (hapus == NULL) {
        printf("Data %d tidak ada dalam linked list\n", key);
        return;
    }

    phapus->next = hapus->next;
    printf("Menghapus %d dari list\n", key);
    bebaskan(hapus);
} 

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}

void ratarataKelas() {
    baca = head;
    int count = 0;
    float sum = 0;

    while (baca != NULL) {
        count++;
        sum += baca->nilai;
        baca = baca->next;
    }

    printf("Nilai Rata-ratanya : %.2f\n", sum / count);
}