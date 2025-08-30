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

void menu (){
    int pil;
    do{
        printf("\nMenu Insert : \n");
        printf("1. Insert Awal\n");
        printf("2. Insert Akhir\n");
        printf("3. Insert Before\n");
        printf("4. Insert After\n");
        printf("5. Exit\n");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch(pil){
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
                if(head == NULL) {
                    printf("SLL masing kosong, tidak bisa insert after\n");
                } else {
                    alokasi();
                    insertAfter();
                    tampil();
                }
                break;
            case 4:
                if(head == NULL) {
                    printf("SLL masing kosong, tidak bisa insert before\n");
                } else {
                    alokasi();
                    insertBefore();
                    tampil();
                }
                break;
            case 5:
                printf("Program keluar...\n");
                exit(0);
                break;
            default:
                printf("Pilihan salah\n");
        }
    }while(pil != 5);   
}

void tampil() {
    Node *cetak;

    if (head == NULL) {
        printf("SLL masih kosong\n");
        return;
    }

    puts("\nData yang telah diinputkan: ");
    printf("No\t Nama\t Nilai \n");
    
    cetak = head;
    while(cetak != NULL) {
        printf("%d\t %s\t %.0f\n ", cetak->no, cetak->nama, cetak->nilai);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi() {
    int no;
    char nama[20];
    float nilai;

    printf("\nMasukkan data siswa :\n");
    printf("No    : ");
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
        p->no = no;
        strcpy(p->nama, nama);
        p->nilai = nilai;
        p->next = NULL;
    }
}

void insertAwal() {
    printf("\nSLL - Insert Awal");
    if(head != NULL){
        p->next = head;
    }
    head = p;
}

void insertAkhir() {
    printf("\nSLL - Insert Akhir");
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
    printf("\nSLL - Insert After");
    Node *after;
    int key;

    printf("\nData tsb disisipkan setelah node ke berapa: ");
    scanf("%d", &key);  

    after = head;
    while(after->no != key) {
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
    printf("\nSLL - Insert Before");
    Node *bef, *pbef;
    int key;

    printf("\nData tsb disisipkan setelah node ke berapa: ");
    scanf("%d", &key);

    if(head->no == key){
        insertAwal();
        return;
    }

    bef = head;
    while(bef->no != key) {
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