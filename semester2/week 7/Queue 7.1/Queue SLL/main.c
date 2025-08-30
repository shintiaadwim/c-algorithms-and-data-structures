#include <stdio.h>
#include <stdlib.h>

typedef char itemType;
typedef struct Node {
    itemType data;
    int prioritas;
    struct Node *next;
} Node;

typedef struct {
    Node *front, *rear;
} queue;

void inisialisasi(queue *);
void enqueue(itemType, int prio, queue *);
itemType dequeue(queue *);
int isFull(queue *);
int isEmpty(queue *);
void tampil(queue *s);
void menuQueue();

int main (){
    menuQueue();
    return 0;
}

void menuQueue() {
    char x;
    int prio, pil;
    
    queue antrian;
    inisialisasi(&antrian);
    do {
        puts("\n== MENU QUEUE USING SLL ==");
        puts("1. Mengisi Queue");
        puts("2. Mengambil isi Queue");
        puts("3. Menampilkan isi Queue");
        puts("4. Exit");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil) {
            case 1:
                printf("Masukkan data anda: ");
                scanf(" %c", &x);
                printf("Nilai prioritasnya : ");
                scanf("%d", &prio);
                enqueue(x, prio, &antrian);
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

void tampil(queue *q) {
    if (isEmpty(q)) {
        printf("Queue kosong\n");
    } else {
        printf("Isi queue saat ini adalah: ");
        printf("\n\nData\tPrioritas\n");
        Node *baca = q->front;
        while (baca != NULL) {
            printf(" %c\t %d\n", baca->data, baca->prioritas);
            baca = baca->next;
        }
        printf("\n");
    }
}

void inisialisasi(queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void enqueue(itemType item, int prio, queue *q) {

    Node *p = (Node *) malloc(sizeof(Node));
    if(!p) {
        puts("Memory tidak bisa dialokasikan");
        return;
    }

    p->data = item;
    p->prioritas = prio;
    p->next = NULL;

    if (isEmpty(q) || prio < q->front->prioritas) {
        p->next = q->front;
        q->front = p;
        if (q->rear == NULL)
            q->rear = p;
    } else {
        Node *temp = q->front;
        while (temp->next != NULL && temp->next->prioritas <= prio) {
            temp = temp->next;
        }
        p->next = temp->next;
        temp->next = p;
        if (p->next == NULL)
            q->rear = p;
    }
}

itemType dequeue(queue *q) {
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

int isFull(queue *q) {
    return 0;
}

int isEmpty(queue *q) {
    return q->front == NULL;
}