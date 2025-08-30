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
        puts("\nMenu SLL :");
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
    int pil;

    puts("\n=== Menu Insert ===");
    puts("1. Insert Awal");
    puts("2. Insert Akhir");
    puts("3. Insert Before");
    puts("4. Insert After");
    puts("5. Tampil");
    puts("6. Exit");

    printf("Masukkan Pilihan Anda : ");
    scanf("%d", &pil);

    if(pil == 1 || pil == 2) {
        alokasi();
        if(pil == 1) {
            insertAwal();
        } else {
            insertAkhir();
        }
    } else if(pil == 5) {
        tampil();
    } else if(pil == 6) {
        printf("Program keluar...\n");
    } else {
        puts("Pilihan salah");
    }
    tampil();
}

void menuDelete () {
    int pil;

    puts("\n=== Menu Delete ===");
    puts("1. Delete Awal");
    puts("2. Delete Akhir");
    puts("3. Delete Tertentu");

    printf("Masukkan pilihan anda: ");
    scanf("%d", &pil);

    if(pil == 1) {
        deleteAwal();
    } else if(pil == 2) {
        deleteAkhir();
    } else if(pil == 3) {
        deleteTertentu();
    } else {
        puts("Pilihan salah");
    }
    tampil();
}

void tampil() {
    Node *cetak;

    puts("\nIsi dari SLL: ");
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

    printf("\nData yang akan dihapus: ");
    scanf("%d", &key);

    hapus = head;
    if(hapus->data == key) {
        deleteAwal();
    } else {
        while(hapus->data != key) {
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