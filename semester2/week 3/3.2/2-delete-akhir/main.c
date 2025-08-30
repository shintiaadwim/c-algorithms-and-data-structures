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
Node *head = NULL, *p;

void alokasi();
void tampil();

void insertAkhir();
void deleteAkhir();
void bebaskan(Node *);

int main() {
    char jwb, hapus;

    puts("SLL DELETE AKHIR - data struct");
    puts("Linked list untuk aplikasi INSERT DI AKHIR");
    puts("Membentuk linked list dg Insert di akhir");

    do {
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');
    
    tampil();
    printf("Mau menghapus node terakhir ? ");
    scanf(" %c", &hapus);
    
    if (hapus == 'y' || hapus == 'Y') {
        printf("\nMenghapus simpul pertama dari list...\n");
        deleteAkhir();
        tampil();
    }
    return 0;
}

void tampil() {
    Node *cetak;

    puts("\nData yang telah diinputkan: ");
    puts("No\t Nama\t Nilai");

    cetak = head;
    while(cetak != NULL) {
        printf("%d\t %s\t %.0f\n", cetak->no, cetak->nama, cetak->nilai);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi() {
    int no;
    char nama[20];
    float nilai;

    printf("\nNo    : ");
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
        strcpy(p->nama, nama);
        p->nilai = nilai;
        p->no = no;
        p->next = NULL;
    }
}

void insertAkhir() {
    Node *tail;

    if(head == NULL) {
        head = p;
    } else {
        tail = head;
        while(tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = p;
        tail = tail->next;
    }
}

void deleteAkhir() {
    Node *hapus, *phapus;

    if (head == NULL) return;
    
    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        while(hapus->next != NULL) {
            phapus = hapus;
            hapus = hapus->next;
        }
        phapus->next = NULL;
    }
    bebaskan(hapus);
} 

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}