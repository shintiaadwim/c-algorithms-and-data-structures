#include <stdio.h>
#include <stdlib.h>

typedef int itemType;
typedef struct simpul {
    itemType data;
    struct simpul *next;
} Node;

Node *head = NULL;

int kosong();
void push(itemType x);
itemType pop();
void tampil();
void menuStack();

int main (){
    menuStack();
    return 0;
}

void menuStack() {
    int pil;
    itemType x;

    do {
        puts("\n== MENU STACK using SLL ==");
        puts("1. Mengisi Stack (PUSH)");
        puts("2. Mengambil Stack (POP)");
        puts("3. Menampilkan isi Stack -> LIFO");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                printf("Masukkan data anda: ");
                scanf("%d", &x);
                push(x);
                break;
            case 2:
                if(!kosong()){
                    printf("Data yang diambil: %d\n", pop());
                } else {
                    printf("Stack kosong, tidak ada data\n");
                }
                break;
            case 3:
                tampil();
                break;
            case 4:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
    } while (pil != 4);
}

void tampil() {
    if(kosong()) {
        printf("Stack kosong\n");
        return;
    }

    Node *cetak = head;
    printf("Isi stack saat ini adalah: ");
    while (cetak != NULL) {
        printf("%d ", cetak->data);
        cetak = cetak->next;
    }
    printf("\n");
}

int kosong() {
    return (head == NULL);
}

void push(itemType x) {
    Node *p = (Node*) malloc(sizeof(Node));
    if (p == NULL) {
        puts("Memori penuh, tidak bisa push data\n");
        exit(1);
    } else {
        p->data = x;
        p->next = head;
        head = p;
    }
}

itemType pop() {
    Node *hapus = head;

    if(kosong()){
        printf("Stack kosong, tidak ada data\n");
        return -1;
    } else {
        itemType x = hapus->data;
        head = head->next;
        free(hapus);
        return(x);
    }
}