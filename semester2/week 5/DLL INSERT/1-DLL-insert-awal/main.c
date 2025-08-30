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
void insertAwal();

int main(){
    char jwb;

    puts("DLL INSERT AWAL");
    do{
        fflush(stdin);
        alokasi();
        insertAwal();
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

void insertAwal(){
    if(head == NULL){
        head = p;
    } else {
        p->next = head;
        head->prev = p;
    }
    head = p;
}