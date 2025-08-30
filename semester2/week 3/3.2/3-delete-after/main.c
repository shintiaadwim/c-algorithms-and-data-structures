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
void deleteAfter();
void bebaskan(Node *);

int main() {
    char jwb, hapus;
    int no;

    puts("SLL DELETE AFTER - data struct");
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

    printf("\nMau menghapus node setelah node ttt ? (y/t) ");
    scanf(" %c", &jwb);
    if (jwb == 'y' || jwb == 'Y') {
        printf("Node yg akan dihapus setelah node berapa ? ");
        scanf("%d", &no);
        deleteAfter();
        tampil();
    }
    tampil();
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

void deleteAfter() {
    // Node *after;
    Node *hapus, *phapus;
    int key;

    printf("Node yang akan dihapus setelah node berapa? ");
    scanf("%d", &key);

    hapus = head;

        while(hapus != NULL && hapus->no != key) {
            if(hapus->next == NULL) {
                printf("%d tidak ada dalam SLL\n", key);
                exit(1);
            } else {
                phapus = hapus;
                hapus = hapus->next;
            }
        }
        phapus = hapus->next;
        phapus->next = hapus->next;
        bebaskan(hapus);
}   

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}