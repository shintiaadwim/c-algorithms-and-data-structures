#include <stdio.h>
#include <stdlib.h>

#define INF 999
#define MAX 100  // Maximum stack size

typedef int itemType;
typedef struct {
    itemType data[MAX];
    int count;
} stack;

int **Q, **P, **R;
int n;

void inisialisasi(stack *s);
int kosong(stack *s);
int penuh(stack *s);
void push(itemType x, stack *s);
itemType pop(stack *s);

void alokasiMatriks();
void inputGraph();
void tampilMatriks(const char *nama, int **M);
void warshallBebanRute();
void warshallJalur();
void tampilRute(int asal, int tujuan);

int main() {
    int asal, tujuan;

    printf("Masukkan jumlah node: ");
    scanf("%d", &n);

    alokasiMatriks();
    inputGraph();

    printf("\nMatriks Q-P-R asal\n");
    tampilMatriks("Beban (Q)", Q);
    tampilMatriks("Jalur (P)", P);
    tampilMatriks("Rute (R)", R);

    warshallBebanRute();
    warshallJalur();

    printf("Matriks Q-P-R baru\n");
    tampilMatriks("Beban (Q)", Q);
    tampilMatriks("Jalur (P)", P);
    tampilMatriks("Rute (R)", R);

    printf("Masukkan asal: ");
    scanf("%d", &asal);
    printf("Masukkan tujuan: ");
    scanf("%d", &tujuan);
    asal--; tujuan--;

    if (Q[asal][tujuan] == INF) {
        printf("Tidak ada jalur dari %d ke %d\n", asal + 1, tujuan + 1);
    } else {
        printf("Rute yang terpendek adalah: ");
        tampilRute(asal, tujuan);
        printf("\nBeban = %d\n", Q[asal][tujuan]);
    }

    for (int i = 0; i < n; i++) {
        free(Q[i]);
        free(P[i]);
        free(R[i]);
    }
    free(Q);
    free(P);
    free(R);

    return 0;
}

void inisialisasi(stack *s) {
    s->count = 0;
}

int kosong(stack *s) {
    return (s->count == 0);
}

int penuh(stack *s) {
    return (s->count == MAX);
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
    if(kosong(s)) {
        printf("Stack kosong, tidak ada data\n");
        return -1;
    } else {
        --s->count;
        return s->data[s->count];
    }
}

void alokasiMatriks() {
    int i;
    Q = (int **)malloc((size_t)n * sizeof(int *));
    P = (int **)malloc((size_t)n * sizeof(int *));
    R = (int **)malloc((size_t)n * sizeof(int *));
    for (i = 0; i < n; i++) {
        Q[i] = (int *)malloc((size_t)n * sizeof(int));
        P[i] = (int *)malloc((size_t)n * sizeof(int));
        R[i] = (int *)malloc((size_t)n * sizeof(int));
    }
}

void inputGraph() {
    int i, j, beban;

    printf("Masukkan beban antar node (0 jika tidak ada):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("Beban dari %d ke %d: ", i + 1, j + 1);
            scanf("%d", &beban);

            if (i == j)
                Q[i][j] = 0;
            else if (beban == 0)
                Q[i][j] = INF;
            else
                Q[i][j] = beban;

            P[i][j] = (Q[i][j] != INF) ? 1 : 0;
            R[i][j] = 0;
        }
    }
}

void tampilMatriks(const char *nama, int **M) {
    int i, j;
    printf("Matriks %s:\n", nama);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (M[i][j] == INF)
                printf("M ");
            else
                printf("%d ", M[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void warshallBebanRute() {
    int i, j, k;
    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                if (Q[i][k] + Q[k][j] < Q[i][j]) {
                    Q[i][j] = Q[i][k] + Q[k][j];
                    R[i][j] = k + 1;  // Store node number (1-based)
                }
}

void warshallJalur() {
    int i, j, k;
    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                P[i][j] = P[i][j] || (P[i][k] && P[k][j]);
}

void tampilRute(int asal, int tujuan) {
    stack s;
    inisialisasi(&s);
    int current = tujuan;
    
    while (current != asal) {
        push(current + 1, &s);
        current = R[asal][current] - 1;
    }
    
    printf("%d", asal + 1);
    while (!kosong(&s)) {
        printf(" -> %d", pop(&s));
    }
}