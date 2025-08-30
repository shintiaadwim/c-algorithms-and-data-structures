#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 20

typedef char itemType;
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
int cekPalindrom(itemType kalimat[], stack *s);
void bersih(itemType *inp, itemType *out);

int main() {
    char jwb;
    itemType input[MAX];
    stack tumpukan;
    
    printf("MENGECEK PALINDROM");
    
    do{
        inisialisasi(&tumpukan);

        printf("\nMasukkan kata yang dicek : ");
        fgets(input, MAX, stdin);
        input[strcspn(input, "\n")] = '\0';

        if(cekPalindrom(input, &tumpukan))
            printf("%s adalah PALINDROM\n", input);
        else
            printf("%s adalah BUKAN PALINDROM\n", input);
        
        printf("\nMau mencoba lagi? (y/t)? : ");
        scanf("%c", &jwb);
        getchar();

    } while (jwb == 'y' || jwb == 'Y');

    printf("Keluar dari program...\n");
    exit(0);
}


void tampil(stack *s) {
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

int cekPalindrom(itemType kalimat[], stack *s) {
    itemType clean[MAX], reversed[MAX];
    bersih(kalimat, clean);
    int i, jumlah = strlen(clean);

    for(i = 0; i < jumlah; i++) {
        push(clean[i], s);
    }

    for(i = 0; i < jumlah; i++) {
        reversed[i] = pop(s);
    }
    reversed[i] = '\0';

    return strcmpi(clean, reversed) == 0;
}

void bersih(itemType *inp, itemType *out) {
    int i, j = 0;
    for(i = 0; inp[i] != '\0'; i++){
        if (isalpha(inp[i]))
            out[j++] = toupper(inp[i]);
    }
    out[j] = '\0';
}
