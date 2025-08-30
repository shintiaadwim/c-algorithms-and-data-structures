#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef char itemType;
typedef struct {
    itemType data[MAX];
    int count, front, rear;
} queue;

void inisialisasi(queue *);
void enqueue(itemType, queue *);
itemType dequeue(queue *);
int isFull(queue *);
int isEmpty(queue *);
void tampil(queue *s);
void menuQueue();

int main() {
    menuQueue();
    return 0;
}

void menuQueue() {
    char x;
    int pil;

    queue antrian;
    inisialisasi(&antrian);
    do {
        puts("\n== MENU QUEUE USING ARRAY ==");
        puts("1. Mengisi Queue (ENQUEUE)");
        puts("2. Mengambil isi Queue (DEQUEUE)");
        puts("3. Menampilkan isi Queue -> FIFO");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
        case 1:
            if (!isFull(&antrian)) {
                printf("Masukkan data anda: ");
                scanf(" %c", &x);
                enqueue(x, &antrian);
            } else {
                printf("\nSTOP!!!\nQueue penuh! Data terakhir gak bisa masuk\n");
            }
            break;
        case 2:
            if (!isEmpty(&antrian)) {
                char item = dequeue(&antrian);
                printf("Item yang anda yang diambil adalah %c\n", item);
            } else {
                printf("Queue kosong, tidak ada data\n");
            }
            break;
        case 3:
            tampil(&antrian);
            break;
        case 4:
            printf("Program keluar...\n");
            break;
        default:
            printf("Pilihan salah\n");
        }
    } while (pil != 4);
}

void tampil(queue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
    } else {
        printf("Isi queue saat ini adalah: ");
        int i = q->front;
        int j = 0;
        while (j < q->count) {
            printf(" %c ", q->data[i]);
            i = (i + 1) % MAX;
            j++;
        }
        printf("\n");
    }
}

void inisialisasi(queue *q) {
    q->count = 0;
    q->front = 0;
    q->rear = 0;
}

void enqueue(itemType item, queue *q) {
    if (isFull(q)) {
        puts("Queue penuh...");
        exit(0);
    } else {
        q->data[q->rear] = item;
        q->rear =(q->rear+1) % MAX;
        q->count++;
    }
}

itemType dequeue(queue *q) {
    itemType temp;
    if (isEmpty(q)) {
        puts("Queue kosong...");
        temp = ' ';
    } 
    else {
        temp = q->data[q->front];
        q->front = (q->front+1) % MAX;
        q->count--;
    }
    return temp;
}

int isFull(queue *q) {
    return (q->count == MAX ? 1 : 0);
}

int isEmpty(queue *q) {
    return (q->count == 0 ? 1 : 0);
}