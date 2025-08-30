#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef char itemType;
typedef struct {
    itemType data [MAX];
    int count, front, rear;
} queue;

void inisialisasi(queue *);
void enqueue(itemType, queue *);
itemType dequeue(queue *);
int isFull(queue *);
int isEmpty(queue *);

int main() {
    queue antrian;
    char jwb, x;
    int i;
    itemType temp;

    inisialisasi(&antrian);
    do {
        fflush(stdin);
        printf("Data yg mau disimpan : ");
        x = getchar();
        fflush(stdin);

        enqueue(x, &antrian);
        printf("Mau lagi (y/t)? : ");
        jwb = getchar();
    } while (jwb == 'y' || jwb == 'Y');

    for(i = 0; i < MAX; i++) {
        temp = dequeue(&antrian);
        printf("%c\n", temp);
    }
    return 0;
}

void inisialisasi(queue *q) {
    q->count = 0;
    q->front = 0;
    q->rear = 0;
}

void enqueue(itemType item, queue *q) {
    if(isFull(q)) {
        puts("Queue penuh...");
        exit(0);
    } else {
        q->data[q->rear] = item;
        q->rear++;
        q->count++;
    }
}

itemType dequeue(queue *q) {
    itemType temp;
    if(isEmpty(q)) {
        puts("Queue kosong...");
        temp = ' ';
    } else {
        temp = q->data[q->front];
        q->front++;
        q->count--;
    }
    return temp;
}

int isFull(queue *q) {
    return(q->count == MAX ? 1 : 0);
}

int isEmpty(queue *q) {
    return(q->count == 0 ? 1 : 0);
}