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
void tampil();

int main() {
    char jwb;

    puts("Linked List untuk aplikasi INSERT DI AWAL");
    puts("Membentuk linked list dg Insert di awal");

    do {
        fflush(stdin);
        alokasi();
        insertAwal();
        fflush(stdin);

        printf("Ada data lagi? (y/t)? : ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');

    puts("");
    tampil();
    return 0;
}

void tampil() {
    Node *cetak;

    puts("\nData yang telah diinputkan: ");
    puts("No\t Nama\t Nilai");

    cetak = head;
    while(cetak != NULL) {
        printf("%d\t %s\t %.0f\n", cetak->no, cetak->nama, cetak->nilai);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi() {
    int no;
    char nama[20];
    float nilai;

    printf("\nNo    : ");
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
        strcpy(p->nama, nama);
        p->nilai = nilai;
        p->no = no;
        p->next = NULL;
    }
}

void insertAwal() {
    if(head != NULL){
        p->next = head;
    }
    head = p;
}

