#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Node;
struct simpul
{
    int data;
    Node *next;
};
Node *head = NULL, *p, *baca, *bef, *cari, *pbef, *hapus, *phapus;

void alokasi();
void tampil();
void menu();

void tambahUrut();
void cariData();
void hapusData();
void bebaskan(Node *);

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
        puts("3. Penghapusan data");
        puts("4. Exit");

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
            printf("Program keluar...\n");
            break;
        default:
            printf("Pilihan salah\n");
        }
    } while (pil != 4);
}

void tampil() {
    baca = head;
    
    printf("\nIsi Linked List: \n");
    while (baca != NULL) {
        printf("%d ", baca->data);
        baca = baca->next;
    }
    printf("\n\n");
}

void alokasi() {
    int x;

    printf("Masukkan datanya : ");
    scanf("%d", &x);

    p = (Node *)malloc(sizeof(Node));
    if (p == NULL){
        puts("Alokasi gagal\n");
        exit(1);
    }
    else {
        p->data = x;
        p->next = NULL;
    }
}

void tambahUrut() {
    if(head == NULL) {
        head = p; 
        return;
    }
    bef = head;
    while(bef != NULL && bef->data < p->data) {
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

    printf("Masukkan data yang dicari : ");
    scanf("%d", &key);

    cari = head;
    while(cari != NULL){
        if(cari->data == key){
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

    printf("Masukkan data yang mau dihapus : ");
    scanf("%d", &key);

    if (head == NULL) {
        printf("Linked list kosong\n");
        return;
    }

    hapus = head;
    phapus = NULL;

    if (hapus->data == key) {
        head = hapus->next;
        printf("Menghapus %d dari list\n", key);
        bebaskan(hapus);
        return;
    }

    while (hapus != NULL && hapus->data != key) {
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