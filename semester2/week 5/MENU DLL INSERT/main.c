#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Dnode;
struct simpul {
    int data;
    Dnode *prev, *next;
};
Dnode *head = NULL, *p, *tail, *aft, *bef;

void alokasi();
void insertAwal();
void insertAkhir();
void insertAfter();
void insertBefore();
void tampil();
void menu();

int main (){
    menu();
    return 0;
}

void menu() {
    int pil;
    do {
        puts("== Menu Insert ==");
        puts("1. Insert Awal");
        puts("2. Insert Akhir");
        puts("3. Insert After");
        puts("4. Insert Before");
        puts("5. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                alokasi();
                insertAwal();
                tampil();
                break;
            case 2:
                alokasi();
                insertAkhir();
                tampil();
                break;
            case 3:
                if (head == NULL) {
                    printf("SLL masih kosong, tidak bisa insert after\n\n");
                } else {
                    alokasi();
                    insertAfter();
                    tampil();
                }
                break;
            case 4:
                if (head == NULL) {
                    printf("SLL masih kosong, tidak bisa insert before\n\n");
                } else {
                    alokasi();
                    insertBefore();
                    tampil();
                }
                break;
            case 5:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
    } while (pil != 5);
}

void tampil() {
    Dnode *baca;

    puts("\nIsi dari DLL :");
    baca = head;
    while(baca != NULL){
        printf("%d ", baca->data);
        baca = baca->next;
    }
    printf("\n\n");
}

void alokasi() {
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

void insertAwal(){
    if(head == NULL){
        head = p;
    } else {
        p->next = head;
        head->prev = p;
    }
    head = p;
}

void insertAkhir(){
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

    printf("Sisipkan after brp? : ");
    scanf("%d", &key);

    aft = head;
    while(aft->data != key){
        if(aft->next == NULL){
            printf("%d tidak ada dalam DLL\n", key);
            stop = 1;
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

void insertBefore(){
    int key;

    printf("Sisipkan before brp? : ");
    scanf("%d", &key);

    bef = head;
    while(bef->data != key) {
        if(bef->next == NULL) {
            printf("Data tidak ada");
            exit(0);
        } else {
            bef = bef->next;
        }
    }
    p->next = bef;
    p->prev = bef->prev;
    if(bef->prev != NULL){
        bef->prev->next = p;
    } else {
        head = p;
    }
    bef->prev = p;
}