#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 5
#define M INT_MAX

typedef struct {
    int data[MAX];
    int count;
} stack;

typedef struct {
    int Q[MAX][MAX];
    int P[MAX][MAX];
    int R[MAX][MAX];
    int count;
} Graph;

void inisialisasi(stack *s);
int kosong(stack *s);
int penuh(stack *s);
int pop(stack *s);
void push(int x, stack *s);
void tampilStack(stack *s);

void inisialisasiGraphStatic(Graph *graph);
void warshallBeban(Graph *graph);
void warshallJalur(Graph *graph);
void tampilMatriks(char *nama, int matriks[MAX][MAX], int size);
void tampilRute(Graph *graph, int asal, int tujuan, stack *s);

int main() {
    Graph graph;
    int asal, tujuan;
    stack s;

    puts("Graph - Warshall");
    inisialisasiGraphStatic(&graph);

    puts("Matriks Q-P-R asal :");
    tampilMatriks("Matriks Beban (Q)", graph.Q, graph.count);
    tampilMatriks("Matriks Jalur (P)", graph.P, graph.count);
    tampilMatriks("Matriks Rute (R)", graph.R, graph.count);

    warshallBeban(&graph);
    warshallJalur(&graph);

    puts("Matriks Q-P-R baru :");
    tampilMatriks("Matriks Beban (Q)", graph.Q, graph.count);
    tampilMatriks("Matriks Jalur (P)", graph.P, graph.count);
    tampilMatriks("Matriks Rute (R)", graph.R, graph.count);

    printf("Masukkan asal   : ");
    scanf("%d", &asal);
    printf("Masukkan tujuan : ");
    scanf("%d", &tujuan);

    asal--; tujuan--;

    if (graph.Q[asal][tujuan] == M) {
        printf("Tidak ada jalur dari %d ke %d\n", asal + 1, tujuan + 1);
    } else {
        inisialisasi(&s);
        tampilRute(&graph, asal, tujuan, &s);
        printf("Rute yang terpendek adalah : ");
        tampilStack(&s);
        printf("Beban = %d\n", graph.Q[asal][tujuan]);
    }
    return 0;
}

void inisialisasi(stack *s) {
    s->count = 0;
}

int kosong(stack *s) {
    return s->count == 0;
}

int penuh(stack *s) {
    return s->count == MAX;
}

void push(int x, stack *s) {
    if (!penuh(s)) {
        s->data[s->count++] = x;
    }
}

int pop(stack *s) {
    if (!kosong(s)) {
        return s->data[--s->count];
    }
    return -1;
}

void tampilStack(stack *s) {
    for (int i = 0; i < s->count; i++) {
        printf("%d", s->data[i] + 1);
        if (i < s->count - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

void inisialisasiGraphStatic(Graph *graph) {
    int i, j;
    graph->count = 5;
    int nilaiBeban[5][5] = {
        {  M,  1,  3,  M,  M },
        {  M,  M,  1,  M,  5 },
        {  3,  M,  M,  2,  M },
        {  M,  M,  M,  M,  1 },
        {  M,  M,  M,  M,  M } 
    };
    int nilaiJalur[5][5] = {
        {  0,  1,  1,  0,  0 },
        {  0,  0,  1,  0,  1 },
        {  1,  0,  0,  1,  0 },
        {  0,  0,  0,  0,  1 },
        {  0,  0,  0,  0,  0 } 
    };

    int nilaiRute[5][5] = {
        {  M,  1,  1,  M,  M },
        {  M,  M,  1,  M,  1 },
        {  1,  M,  M,  1,  M },
        {  M,  M,  M,  M,  1 },
        {  M,  M,  M,  M,  M } 
    };

    // int nilaiRute[MAX][MAX];
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            nilaiRute[i][j] = M;
        }
    }

    for (i = 0; i < graph->count; i++) {
        for (j = 0; j < graph->count; j++) {
            graph->Q[i][j] = nilaiBeban[i][j];
            graph->P[i][j] = nilaiJalur[i][j];
            graph->R[i][j] = nilaiRute[i][j];
        }
    }
}

void warshallBeban(Graph *graph) {
    for (int k = 0; k < MAX; k++) {
        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                if (graph->Q[i][k] != M && graph->Q[k][j] != M) {
                    if (graph->Q[i][k] + graph->Q[k][j] < graph->Q[i][j]) {
                        graph->Q[i][j] = graph->Q[i][k] + graph->Q[k][j];
                        graph->R[i][j] = k;
                    }
                }
            }
        }
    }
}

void warshallJalur(Graph *graph) {
    int i, j, k;
    for (k = 0; k < MAX; k++) {
        for (i = 0; i < MAX; i++) {
            for (j = 0; j < MAX; j++) {
                graph->P[i][j] = graph->P[i][j] || (graph->P[i][k] && graph->P[k][j]);
            }
        }
    }
}

void tampilMatriks(char *nama, int matriks[MAX][MAX], int size) {
    printf("%s\n", nama);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (matriks[i][j] == M)
                printf("M ");
            else
                printf("%d ", matriks[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void tampilRute(Graph *graph, int asal, int tujuan, stack *s) {
    if (asal == tujuan) {
        push(asal, s);
    } else if (graph->R[asal][tujuan] == M) {
        push(asal, s);
        push(tujuan, s);
    } else {
        int k = graph->R[asal][tujuan];
        tampilRute(graph, asal, k, s);
        s->count--;
        tampilRute(graph, k, tujuan, s);
    }
}