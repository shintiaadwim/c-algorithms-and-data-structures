#include <stdio.h>
#include <stdlib.h>
#define MAX 10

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

int operator(itemType pil);
void infixToPostfix(char ch, stack *s);

int main() {
    char jwb;
    stack tumpukan;
    inisialisasi(&tumpukan);
    char input[20], ch;
    
    printf("MENGUBAH NOTASI INFIX MENJADI POSTFIX\n");
    printf("DENGAN MEMANFAATKAN STRUKTUR STACK\n");
    
    do{
        fflush(stdin);
        printf("\nMasukan ekspresi dalam notasi infix  : ");
        fgets(input, 20, stdin);
        
        printf("Ungkapan postfixnya : ");
        
        int i = 0;
        ch = input[i];
        while (ch != '\n' && ch != '\0') {
            infixToPostfix(ch, &tumpukan);
            ch = input[++i];
        }

        while (!kosong(&tumpukan)) {
            printf("%c ", pop(&tumpukan));
        }

        printf("\nMau mencoba lagi? (y/t) : ");
        scanf("%c", &jwb);
        puts(" ");

    } while (jwb == 'y' || jwb == 'Y');
    return 0;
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
        x = s->data[--s->count];
        return(x);
    }
}

int operator(itemType pil) {
    if (pil == '^') {
        return 3;
    } else if (pil == '*' || pil == '/') {
        return 2;
    } else if (pil == '+' || pil == '-') {
        return 1;
    } else if (pil == '(' || pil == ')') {
        return 0;
    } else {
        return -1;
    }
}

void infixToPostfix(char ch, stack *s) {
    if (operator(ch) == -1) {
        printf("%c ", ch);
        return;
    }

    if(ch == '(') {
        push(ch, s);
        return;
    }

    if(ch == ')'){
        while(s->data[s->count-1] != '('){
            printf("%c ", pop(s));
            }
        pop(s);
        return;
    }

    if (kosong(s) || operator(ch) > operator(s->data[s->count-1])) {
        push(ch, s);
        return;
    } else {
        printf("%c ", pop(s));
        push(ch, s);
    }
}