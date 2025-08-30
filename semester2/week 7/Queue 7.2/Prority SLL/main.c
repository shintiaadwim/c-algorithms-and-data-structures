#include <stdio.h>
#include <stdlib.h>

typedef char itemType;

typedef struct Node {
    itemType data;
    struct Node *next;
} Node;

typedef struct {
    Node *front, *rear;
} PriorityQueue;

void inisialisasi(PriorityQueue *);
void enPriorityQueue(itemType, PriorityQueue *);
itemType dePriorityQueue(PriorityQueue *);
int isFull(PriorityQueue *);
int isEmpty(PriorityQueue *);
void tampil(PriorityQueue *s);
void menuPriorityQueue();

int main (){
    menuPriorityQueue();
    return 0;
}

void menuPriorityQueue() {
    int pil, prio;
    itemType data;

    PriorityQueue antrian;
    inisialisasi(&antrian);
    do {
        puts("\n== MENU PRIORITY QUEUE USING SLL ==");
        puts("1. Mengisi Queue (ENQUEUE)");
        puts("2. Mengambil isi Queue (DEQUEUE)");
        puts("3. Menampilkan isi Queue -> FIFO");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                printf("Masukkan data anda: ");
                scanf(" %c", &data);
                printf("Nilai Prioritasnya: ");
                scanf(" %d", &data);
                enqueue(data, prio, &antrian);
                break;
            case 2:
                if(!isEmpty(&antrian)){
                    char item = dequeue(&antrian);
                    printf("Item yang anda diambil adalah %c\n", item);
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

void tampil(PriorityQueue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
    } else {
        printf("Isi queue saat ini adalah: ");
        Node *baca = q->front;
        while (baca != NULL) {
            printf(" %c ", baca->data);
            baca = baca->next;
        }
        printf("\n");
    }
}

void inisialisasi(PriorityQueue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(itemType item, PriorityQueue *q) {
    Node *p = (Node *) malloc(sizeof(Node));
    if(!p) {
        puts("Memory tidak bisa dialokasikan");
        return;
    }

    p->data = item;
    p->next = NULL;

    if (isEmpty(q)) {
        q->front = q->rear = p;
    } else {
        q->rear->next = p;
        q->rear = p;
    }
}

itemType dequeue(PriorityQueue *q) {
    if(isEmpty(q)) {
        puts("Queue kosong...");
        return ' ';
    } 

    Node *temp = q->front;
    itemType item = temp->data;
    q->front = q->front->next;
    free(temp);

    if(q->front == NULL) {
        q->rear = NULL;
    }
    return item;
}

int isFull(PriorityQueue *q) {
    return 0;
}

int isEmpty(PriorityQueue *q) {
    return q->front == NULL;
}