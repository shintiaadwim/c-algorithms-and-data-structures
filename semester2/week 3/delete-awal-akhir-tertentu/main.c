#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Node;
struct simpul {
    int data;
    Node *next;
};
Node *head = NULL, *p;

void alokasi();
void insertAkhir();
void tampil();

void deleteAwal();
void deleteAkhir();
void deleteTertentu();
void bebaskan(Node *);

int main() {

    char jwb;
    puts("Single Linked List - Insert Akhir");
    do {
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');
    
    tampil();
    printf("menghapus node posisi tertentu..");
    fflush(stdin);
    // deleteAwal();
    // deleteAkhir();
    deleteTertentu();
    tampil();
    return 0;
}

void tampil() {
    Node *cetak;

    puts("\nIsi dari SLL: ");
    cetak = head;
    while(cetak != NULL) {
        printf("%d ", cetak->data);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi() {
    int x;

    printf("Masukkan data: ");
    scanf("%d", &x);
    
    p = (Node *) malloc(sizeof(Node));
    if(p == NULL) {
        puts("Alokasi gagal\n");
        exit(1);
    } else {
        p->data = x;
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

void deleteAwal() {
    Node *hapus;

    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        head = hapus->next;
        bebaskan(hapus);
    }
}

void deleteAkhir() {
    Node *hapus, *phapus;
    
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

void deleteTertentu() {
    Node *hapus, *phapus;
    int key;

    printf("\nData yang akan dihapus: ");
    scanf("%d", &key);

    hapus = head;
    if(hapus->data == key) {
        deleteAwal();
    } else {
        while(hapus->data != key) {
            if(hapus->next == NULL) {
                printf("%d tidak ada dalam SLL\n", key);
            } else {
                phapus = hapus;
                hapus = hapus->next;
            }
        }
        phapus->next = hapus->next;
        bebaskan(hapus);
    }
}   

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}