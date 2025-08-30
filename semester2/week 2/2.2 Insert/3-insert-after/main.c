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
void insertAkhir();
void insertAfter();
void tampil();

int main() {
    char jwb, tambahData;

    puts("Linked List untuk aplikasi INSERT DI AFTER");
    puts("Membentuk linked list dg Insert di akhir");

    do {
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Ada data lagi (y/t)? : ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');

    printf("\nIngin memasukkan data setelah data tertentu (y/t)? : ");
    scanf(" %c", &tambahData);

    if (tambahData == 'y' || tambahData == 'Y') {
        alokasi();
        insertAfter();
        tampil();
    }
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

    printf("Data tsb disipkan setelah nomer berapa : ");
    scanf("%d", &key);  

    after = head;
    while(after->no != key) {
        if(after->next == NULL) {
            printf("%d tidak ada dalam SLL\n", key);
            free(p);
        } else {
            after = after->next;
        }
    }
    p->next = after->next;
    after->next = p;
}