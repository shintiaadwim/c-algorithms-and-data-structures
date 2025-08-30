#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Dnode;
struct simpul {
    int data;
    Dnode *prev, *next;
};
Dnode *head = NULL, *p, *hapus;

void alokasi();
void tampil();

void insertAkhir();
void deleteTertentu();
void bebaskan(Dnode *);

int main() {

    char jwb;
    puts("DLL DELETE TTT");
    do {
        fflush(stdin);
        alokasi();
        insertAkhir();
        fflush(stdin);

        printf("Mau lagi? (y/t): ");
        scanf(" %c", &jwb);
    } while(jwb == 'y' || jwb == 'Y');
    
    tampil();
    printf("\nMenghapus data posisi ttt...\n");
    deleteTertentu();
    tampil();
    return 0;
}

void tampil() {
    Dnode *baca;

    puts("Isi dari DLL:");
    baca = head;
    while(baca != NULL){
        printf("%d\n", baca->data);
        baca = baca->next;
    }
}

void alokasi() {
    int x;

    printf("Data yg mau disimpan?: ");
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

void insertAkhir() {
    Dnode *tail;

    if(head == NULL) {
        head = p;
    } else {
        tail = head;
        while(tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = p;
        // tail = tail->next;
        p->prev = tail;
    }
}

void deleteAwal() {
    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        hapus = head;
        head = hapus->next;
        hapus->next->prev = NULL;
    }
    bebaskan(hapus);
    hapus = NULL;
} 

void deleteAkhir() {
    hapus = head;
    if(hapus->next == NULL) {
        head = NULL;
    } else {
        while(hapus->next != NULL) {
            hapus = hapus->next;
        }
        hapus->prev->next = NULL;
    }
    bebaskan(hapus);
    hapus = NULL;
} 

void deleteTertentu() {
    int key, stop = 0;

    printf("Data yg mau dihapus? ");
    scanf("%d", &key);

    hapus = head;
    while(hapus->data != key) {
        if(hapus->next == NULL) {
            printf("%d tidak ada dalam DLL\n", key);
            stop = 1;
        } else {
            hapus = hapus->next;
        }
    }
    if(!stop) {
        if(head->data == key) {
            deleteAwal();
        } else if (hapus->next == NULL){
            deleteAkhir();
        } else {
            hapus->prev->next = hapus->next;
            hapus->next->prev = hapus->next;
        }
    }
    bebaskan(hapus);
    hapus = NULL;
} 

void bebaskan(Dnode *x) {
    free(x);
    x = NULL;
}