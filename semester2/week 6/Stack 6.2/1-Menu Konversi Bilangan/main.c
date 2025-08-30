#include <stdio.h>
#include <stdlib.h>
#define MAX 32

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

void konversiDesimal(stack *s, int angkaDesimal, int x);
void tampil(stack *s);
void menuStack();

int main (){
    menuStack();
    return 0;
}

void menuStack() {
    int pil, desimal;
    stack tumpukan;
    inisialisasi(&tumpukan);
    
    puts("\n== KONVERSI BILANGAN DESIMAL ==");
    printf("Masukkan bilangan desimal yang akan di konversi : ");
    scanf("%d", &desimal);

    do {
        
        puts("\n== MENU KONVERSI ==");
        puts("1. BINER");
        puts("2. OKTAL");
        puts("3. HEKSADESIMAL");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                printf("Hasil konversi %d ke BINER = ", desimal);
                konversiDesimal(&tumpukan, desimal, 2);
                tampil(&tumpukan);
                break;
            case 2:
                printf("Hasil konversi %d ke OKTAL = ", desimal);
                konversiDesimal(&tumpukan, desimal, 8);
                tampil(&tumpukan);
                break;
            case 3:
                printf("Hasil konversi %d ke HEKSADESIMAL = ", desimal);
                konversiDesimal(&tumpukan, desimal, 16);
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
    while(!kosong(s)) {
        int value = pop(s);
        if (value >= 10) {
            printf("%c", value - 10 + 'A');  // 10 = A, 11 = B, ..., 15 = F
        } else {
            printf("%d", value);
        }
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

void konversiDesimal(stack *s, int angkaDesimal, int x) {
    while (angkaDesimal != 0) {
        push(angkaDesimal % x, s);
        angkaDesimal /= x;
    }
}