#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Dnode;
struct simpul{
    int data;
    Dnode *prev, *next;
};
Dnode *head = NULL, *p;

void alokasi();
void tampil();
void insertAkhir();

int main(){
    char jwb;

    puts("DLL INSERT AKHIR");
    do{
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t)? : ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');

    tampil();
    return 0;
}

void alokasi(){
    int x;

    printf("Data yg mau disimpan? : ");
    scanf("%d", &x);

    p = (Dnode *)malloc(sizeof(Dnode));
    if(p == NULL){
        printf("Alokasi gagal\n");
        exit(0);
    } else {
        p->data = x;
        p->next = NULL;
        p->prev = NULL;
    }

}

void tampil(){
    Dnode *baca;

    puts("\nIsi dari DLL:");
    baca = head;
    while(baca != NULL){
        printf("%d ", baca->data);
        baca = baca->next;
    }
    printf("\n\n");
}

void insertAkhir(){
    Dnode *tail;

    if(head == NULL) {
        head = p;
    } else {
        tail = head;
        while(tail->next != NULL) {
            tail = tail->next;
        }
        p->prev = tail;
        tail->next = p;
        tail = p;
    }
}