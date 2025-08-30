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

void deleteAwal();
void deleteAkhir();
void deleteTertentu();
void bebaskan(Node *);

void menuSLL();
void menuInsert();
void menuDelete();

int main () {
    menuSLL();
    return 0;
}

void menuSLL() {
    int pil;
    do {
        puts("\n== MENU UTAMA ==");
        puts("1. Menu Insert");
        puts("2. Menu Delete");
        puts("3. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                menuInsert();
                break;
            case 2:
                menuDelete();
                break;
            case 3:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
    } while (pil != 3);
}   

void menuInsert() {
    char pil;
    do {
        alokasi();

        puts("\n== MENU INSERT ==");
        puts("a. Insert Awal");
        puts("b. Insert Akhir");
        puts("c. Insert Before");
        puts("d. Insert After");

        printf("Masukkan Pilihan Anda : ");
        scanf(" %c", &pil);

        printf("Membentuk linked list dengan Insert di ");

        if (pil == 'a') {
            insertAwal();
            printf("Awal\n");
            tampil();
            break;
        } else if (pil == 'b') {
            insertAkhir();
            printf("Akhir\n");
        } else if (pil == 'c') {
            insertAfter();
            printf("After\n");
        } else if (pil == 'd') {
            insertBefore();
            printf("Before\n");
        } else {
            puts("Pilihan salah");
        }
        tampil();
    } while (pil != 'd');
}

void menuDelete () {
    char pil;

    do {
        puts("\n== MENU DELETE ==");
        puts("a. Delete Awal");
        puts("b. Delete Akhir");
        puts("c. Delete Tertentu");
    
        printf("Masukkan pilihan anda: ");
        scanf(" %c", &pil);
    
        if(pil == 'a') {
            deleteAwal();
        } else if(pil == 'b') {
            deleteAkhir();
        } else if(pil == 'c') {
            deleteTertentu();
        } else {
            puts("Pilihan salah");
        }
        tampil();
    } while(pil != 'c');
}

void tampil() {
    Node *cetak;

    puts("\nData yang telah diinputkan: ");
    puts("No\t Nama\t Nilai \n");
    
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

    printf("Data tsb disipkan setelah nomer berapa : ");
    scanf("%d", &key);  

    after = head;
    while(after->no != key) {
        if(after->next == NULL) {
            printf("%d tidak ada dalam SLL\n", key);
            free(p);
            return;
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

    printf("\nData tsb disisipkan sebelum node ke berapa: ");
    scanf("%d", &key);

    if(head->no == key){
        insertAwal();
        return;
    }

    bef = head;
    while(bef->no != key) {
        if(bef->next == NULL) {
            printf("%d tidak ada dalam SLL\n", key);
            return;
        } else {
            pbef = bef;
            bef = bef->next;
        }
    }
    p->next = bef;
    pbef->next = p;
}

void deleteAwal() {
    Node *hapus;

    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        head = hapus->next;
        bebaskan(hapus);
    }
}

void deleteAkhir() {
    Node *hapus, *phapus;
    
    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        while(hapus->next != NULL) {
            phapus = hapus;
            hapus = hapus->next;
        }
        phapus->next = NULL;
    }
    bebaskan(hapus);
}

void deleteTertentu() {
    Node *hapus, *phapus;
    int key;

    puts("Node yang akan dihapus? ");
    scanf("%d", &key);

    hapus = head;
    if(hapus->no == key) {
        deleteAwal();
    } else {
        while(hapus->no != key) {
            if(hapus->next == NULL) {
                printf("%d tidak ada dalam SLL\n", key);
            } else {
                phapus = hapus;
                hapus = hapus->next;
            }
        }
        phapus->next = hapus->next;
        bebaskan(hapus);
    }
}   

void bebaskan(Node *x) {
    free(x);
    x = NULL;
}