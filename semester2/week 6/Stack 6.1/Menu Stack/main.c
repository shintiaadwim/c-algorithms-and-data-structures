#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef int itemType;
typedef struct {
    itemType data[MAX];
    int count;
} stack;

void inisialisasi(stack *s);
int kosong(stack *s);
int penuh(stack *s);
void push(itemType x, stack *s);
itemType pop(stack *s);
void tampil(stack *s);
void menuStack();

int main (){
    menuStack();
    return 0;
}

void menuStack() {
    int pil;
    itemType x;
    stack tumpukan;
    inisialisasi(&tumpukan);

    do {
        puts("\n== MENU STACK USING ARRAY ==");
        puts("1. Mengisi Stack (PUSH)");
        puts("2. Mengambil Stack (POP)");
        puts("3. Menampilkan isi Stack -> LIFO");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                if(!penuh(&tumpukan)) {
                    printf("Masukkan data anda: ");
                    scanf("%d", &x);
                    push(x, &tumpukan);
                } else {
                    printf("Stack penuh dan tidak bisa menyimpan data\n");
                }
                break;
            case 2:
                if(!kosong(&tumpukan)){
                    printf("Data yang diambil: %d\n", pop(&tumpukan));
                } else {
                    printf("Stack kosong, tidak ada data\n");
                }
                break;
            case 3:
                tampil(&tumpukan);
                break;
            case 4:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
    } while (pil != 4);
}

void tampil(stack *s) {
    printf("Isi stack saat ini adalah: ");
    while(!kosong(s)) {
        printf(" %d ", pop(s));
    }
    printf("\n");
}

void inisialisasi(stack *s) {
    s->count = 0;
}

int kosong(stack *s) {
    if(s->count == 0) {
        return(1);      //jika kosong
    } else {
        return(0);      //jika tidak kosong
    }
}

int penuh(stack *s) {
    if(s->count == MAX) {
        return(1);      //jika penuh
    } else {
        return(0);      //jika tidak penuh
    }
}

void push(itemType x, stack *s) {
    if(penuh(s)) {
        printf("Stack penuh dan tidak bisa menyimpan data\n");
    } else {
        s->data[s->count] = x;
        s->count++;
    }
}

itemType pop(stack *s) {
    itemType x;

    if(kosong(s)){
        printf("Stack kosong, tidak ada data\n");
        return(' ');
    } else {
        --s->count;
        x = s->data[s->count];
        return(x);
    }
}