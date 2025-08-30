#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef int itemType;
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
void tampilMinMax(queue *);
void cariData(queue *);
void menuQueue();

int main() {
    menuQueue();
    return 0;
}

void menuQueue() {
    int pil, x;

    queue antrian;
    inisialisasi(&antrian);
    do {
        puts("\n== MENU QUEUE USING ARRAY ==");
        puts("1. Tambah Data");
        puts("2. Hapus Data");
        puts("3. Tampilkan data min & max");
        puts("4. Cari Data");
        puts("5. Cetak isi Queue");
        puts("6. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
        case 1:
            if (!isFull(&antrian)) {
                printf("Masukkan data anda: ");
                scanf(" %d", &x);
                enqueue(x, &antrian);
            } else {
                printf("\nSTOP!!!\nQueue penuh! Data terakhir gak bisa masuk\n");
            }
            break;
        case 2:
            if (!isEmpty(&antrian)) {
                x = dequeue(&antrian);
                printf("Item yang Anda ambil adalah %d\n", x);
            } else {
                printf("Queue kosong! Tidak bisa hapus data\n");
            }
            break;
        case 3:
            tampilMinMax(&antrian);
            break;
        case 4:
            cariData(&antrian);
            break;
        case 5:
            tampil(&antrian);
            break;
        case 6:
            printf("Program keluar...\n");
            break;
        default:
            printf("Pilihan salah\n");
        }
    } while (pil != 6);
}

void tampil(queue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
    } else {
        printf("Isi queue saat ini adalah: ");
        int i = q->front;
        int j = 0;
        while (j < q->count) {
            printf(" %d ", q->data[i]);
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

void tampilMinMax(queue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
        return;
    } 
    
    int min = q->data[q->front];
    int max = q->data[q->front];

    int i = q->front;
    int j = 0;
    while (j < q->count) {
        if (q->data[i] < min) {
            min = q->data[i];
        }
        if (q->data[i] > max) {
            max = q->data[i];
        }
        i = (i + 1) % MAX;
        j++;
    }

    printf("Data terkecil = %d\n", min);
    printf("Data terbesar = %d\n", max);
}

void cariData(queue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
        return;
    } 

    int cari, ketemu = 0;
    printf("Data yang dicari: ");
    scanf("%d", &cari);

    int i = q->front;
    int j = 0;
    while (j < q->count) {
        if (q->data[i] == cari) {
            ketemu = 1;
            break;
        }
        i = (i + 1) % MAX;
        j++;
    }

    if (ketemu)
        printf("%d ada dalam Queue\n", cari);
    else
        printf("%d tidak ada dalam Queue\n", cari);
}