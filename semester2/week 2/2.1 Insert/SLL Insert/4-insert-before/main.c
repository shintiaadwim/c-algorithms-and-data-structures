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
void insertBefore();
void tampil();

int main() {

    char jwb;
    puts("Single Linked  - Insert Akhir");
    do {
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');
    
    tampil();
    fflush(stdin);
    puts("\nInsert before node tertentu");
    alokasi();
    fflush(stdin);
    insertBefore();
    tampil();
    return 0;
}

void tampil() {
    Node *cetak;

    puts("\nIsi dari SLL Insert Akhir: ");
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

void insertBefore() {
    Node *bef, *pbef;
    int key;

    printf("sisipkan sebelum node ke berapa: ");
    scanf("%d", &key);

    bef = head;
    while(bef->data != key) {
        if(bef->next == NULL) {
            printf("%d tidak ada dalam SLL\n", key);
            exit(0);
        } else {
            pbef = bef;
            bef = bef->next;
        }
    }
    p->next = bef;
    pbef->next = p;
}