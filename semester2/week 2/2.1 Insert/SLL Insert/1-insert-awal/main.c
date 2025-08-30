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
void tampil();

int main() {

    char jwb;
    puts("Single Linked List - Insert Awal");
    do {
        fflush(stdin);
        alokasi();
        insertAwal();
        fflush(stdin);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');
    puts("");
    tampil();
    return 0;
}

void tampil() {
    Node *cetak;

    puts("\nIsi dari SLL Insert Awal: ");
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