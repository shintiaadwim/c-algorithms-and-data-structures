#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Node;
struct simpul {
    int data;
    Node *next;
};
Node *head = NULL, *p;

void alokasi();
void tampil();

void insertAkhir();
void deleteAkhir();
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
    while (head != NULL) {
        printf("\nMenghapus data posisi akhir...\n");
        deleteAkhir();
        tampil();
    }
    return 0;
}

void tampil() {
    Node *cetak;

    if (head == NULL) {
        printf("\nIsi dari SLL:\nKosong\n");
        return;
    }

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

// void deleteAkhir() {
//     Node *hapus, *phapus;
    
//     hapus = head;
//     if(hapus->next == NULL) {
//         head = NULL;
//     } else {
//         while(hapus->next != NULL) {
//             phapus = hapus;
//             hapus = hapus->next;
//         }
//         phapus->next = NULL;
//     }
//     bebaskan(hapus);
// } 

void deleteAkhir() {
    Node *hapus, *phapus;
    
    hapus = head;
    while (hapus->next != NULL) {
        phapus = hapus;
        hapus = hapus->next;
    }
    if (hapus == head) {
        head = NULL;
        phapus = NULL;
    } else {
        phapus->next = NULL;
    }
    bebaskan(hapus);
}

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}