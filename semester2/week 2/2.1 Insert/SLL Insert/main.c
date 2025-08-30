#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Node;
struct simpul {
    int data;
    Node *next;
};
Node *head = NULL, *p;

void alokasi();
void insertAwal();
void insertAkhir();
void insertAfter();
void insertBefore();
void tampil();

int main() {

    char jwb;
    puts("Single Linked List - Insert Akhir");
    do {
        fflush(stdin);
        alokasi();
        // insertAwal();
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
    // insertAfter();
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

void insertAwal() {
    if(head != NULL){
        p->next = head;
    }
    head = p;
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

void insertAfter() {
    Node *after;
    int key;

    printf("sisipkan setelah node ke berapa: ");
    scanf("%d", &key);  

    after = head;
    while(after->data != key) {
        if(after->next == NULL) {
            printf("%d tidak ada dalam SLL\n", key);
            exit(0);
        } else {
            after = after->next;
        }
    }
    p->next = after->next;
    after->next = p;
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