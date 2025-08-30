#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define MAX 20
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

void inputGraphDinamis(Graph *graph);
void inisialisasiGraphStatic(Graph *graph);
void warshallBeban(Graph *graph);
void warshallJalur(Graph *graph);
void tampilMatriks(char *nama, int matriks[MAX][MAX], int size);
void tampilRute(Graph *graph, int asal, int tujuan, stack *s);
void tampilRuteTerpendek(Graph *graph, int asal, int tujuan);

int main() {
    Graph graph;
    int asal, tujuan, pil;

    puts("Graph - Warshall");
    puts("1. Graph Static");
    puts("2. Graph Dinamis");
    printf("Masukkan pilihan [1/2] : ");
    scanf("%d", &pil);

    if (pil == 1) {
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
        // tampilMatriks("Matriks Rute (R)", graph.R, graph.count);

        printf("Masukkan asal   : ");
        scanf("%d", &asal);
        printf("Masukkan tujuan : ");
        scanf("%d", &tujuan);

        tampilRuteTerpendek(&graph, asal -1, tujuan -1);

    } else {
        inputGraphDinamis(&graph);
        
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
    
        tampilRuteTerpendek(&graph, asal -1, tujuan -1);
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

void inputGraphDinamis(Graph *graph) {
    int i, j, nodes, weight, path;
    
    printf("Masukkan jumlah node : ");
    scanf("%d", &nodes);
    
    if (nodes <= 0 || nodes > MAX) {
        printf("Jumlah node tidak valid. Menggunakan default %d.\n", MAX);
        nodes = MAX;
    }
    
    graph->count = nodes;
    for (i = 0; i < nodes; i++) {
        for (j = 0; j < nodes; j++) {
            graph->Q[i][j] = M;
            graph->P[i][j] = 0;
            graph->R[i][j] = M;
        }
    }
    
    for (i = 0; i < nodes; i++) {
        for (j = 0; j < nodes; j++) {
            if (i == j) continue;
            
            printf("Apakah ada jalur dari node %d ke %d? (1/0): ", i+1, j+1);
            scanf("%d", &path);
            
            if (path == 1) {
                printf("Masukkan beban dari node %d ke %d: ", i+1, j+1);
                scanf("%d", &weight);
                
                graph->Q[i][j] = weight;
                graph->P[i][j] = 1;
                graph->R[i][j] = M;
            }
        }
    }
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

    for (i = 0; i < graph->count; i++) {
        for (j = 0; j < graph->count; j++) {
            graph->Q[i][j] = nilaiBeban[i][j];
            graph->P[i][j] = nilaiJalur[i][j];
            graph->R[i][j] = nilaiRute[i][j];
        }
    }
}

void warshallBeban(Graph *graph) {
    for (int k = 0; k < graph->count; k++) {
        for (int i = 0; i < graph->count; i++) {
            for (int j = 0; j < graph->count; j++) {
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
    for (k = 0; k < graph->count; k++) {
        for (i = 0; i < graph->count; i++) {
            for (j = 0; j < graph->count; j++) {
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
    } else {
        int k = graph->R[asal][tujuan];
        if (k == M) {
            push(asal, s);
            push(tujuan, s);
        } else if (k == asal || k == tujuan) {
            push(asal, s);
            push(tujuan, s);
        } else {
            tampilRute(graph, asal, k, s);
            s->count--; // hilangkan duplikat tengah
            tampilRute(graph, k, tujuan, s);
        }
    }
}




// void tampilRute(Graph *graph, int asal, int tujuan, stack *s) {
//     if (asal == tujuan) {
//         push(asal, s);
//     } else if (graph->R[asal][tujuan] == M) {
//         push(asal, s);
//         push(tujuan, s);
//     } else {
//         int k = graph->R[asal][tujuan];
//         if (k == asal || k == tujuan) {
//             push(asal, s);
//             push(tujuan, s);
//         } else {
//             tampilRute(graph, asal, k, s);
//             tampilRute(graph, k, tujuan, s);
//         }
//     }
// }

void tampilRuteTerpendek(Graph *graph, int asal, int tujuan) {
    stack s;
    
    if (asal < 0 || asal >= graph->count || tujuan < 0 || tujuan >= graph->count) {
        printf("Node tidak valid!\n");
    } else if (graph->Q[asal][tujuan] == M) {
        printf("Tidak ada jalur dari %d ke %d\n", asal + 1, tujuan + 1);
    } else {
        inisialisasi(&s);
        tampilRute(graph, asal, tujuan, &s);
        printf("Rute yang terpendek adalah : ");
        tampilStack(&s);
        printf("Beban = %d\n", graph->Q[asal][tujuan]);
    }
}