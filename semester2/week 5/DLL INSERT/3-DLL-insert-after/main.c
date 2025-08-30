#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Dnode;
struct simpul{
    int data;
    Dnode *prev, *next;
};
Dnode *head = NULL, *p, *aft;

void alokasi();
void tampil();
void insertAkhir();
void insertAfter();


int main(){
    char jwb;
    puts("DLL INSERT AFTER");
    do{
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t)? : ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');

    tampil();
    puts("\nInsert After...");
    fflush(stdin);
    alokasi();
    fflush(stdin);
    insertAfter();
    tampil();
    return 0;
}

void alokasi(){
    int x;

    printf("Data yg mau disimpan? : ");
    scanf("%d", &x);

    p = (Dnode *)malloc(sizeof(Dnode));
    if(p == NULL){
        printf("gagal\n");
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

void insertAfter(){
    int key, stop = 0;

    printf("Sisipkan after ke brp? : ");
    scanf("%d", &key);

    aft = head;
    while(aft->data != key){
        if(aft->next == NULL){
            printf("%d tidak ada dalam DLL\n", key);
            exit(0);
        } else {
            aft = aft->next;
        }
    }
    if(!stop){
        p->next = aft->next;
        p->prev = aft;
        if(aft->next != NULL) {
            aft->next->prev = p;
        }
        aft->next = p;
    }
}