#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node Tree;
struct node {
    int data;
    Tree *left;
    Tree *right;
};
Tree *root = NULL;

void alokasi(int x);
void inorder(Tree *node);
void preorder(Tree *node);
void postorder(Tree *node);
int searchWithLevel(Tree *node, int data, int level);

void tampil();
void generate(int arr[], int n);
void menu();

int main() {
    menu();
    return 0;
}

void menu() {
    int n, choice, key, level;
    
    printf("Masukkan jumlah elemen : ");
    scanf("%d", &n);
    
    int *data = (int *)malloc(n * sizeof(int));
    if (data == NULL) {
        printf("Alokasi memori gagal\n");
        exit(1);
    }
    
    generate(data, n);
    
    printf("Data generate : ");
    for (int i = 0; i < n; i++) {
        printf("%d ", data[i]);
        alokasi(data[i]);
    }
    printf("\n\n");
    
    do {
        puts("=== MENU TREE ===");
        puts("1. Pencarian (output berupa level dari tree)");
        puts("2. Traversal (preorder, inorder, postorder) cetak angkanya");
        puts("3. Keluar");
        printf("Masukkan pilihan anda : ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Masukkan nilai yang dicari: ");
                scanf("%d", &key);
                level = searchWithLevel(root, key, 1);
                if (level != -1) {
                    printf("Nilai %d adalah level %d\n", key, level);
                } else {
                    printf("Nilai %d tidak ditemukan\n", key);
                }
                break;
            case 2:
                printf("\nPreorder traversal  : ");
                preorder(root);
                
                printf("\nInorder traversal   : ");
                inorder(root);
                
                printf("\nPostorder traversal : ");
                postorder(root);
                printf("\n");
                break;
            case 3:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan salah\n");
        }
        
        printf("\n");
    } while (choice != 3);
    
    free(data);
}

void generate(int arr[], int n) {
    srand((unsigned)time(0));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1;
    }
}

void tampil() {
    printf("Isi Binary Tree (inorder traversal):\n");
    inorder(root);
    printf("\n");
}

void alokasi(int x) {
    Tree *baru = (Tree *)malloc(sizeof(Tree));
    if (baru == NULL) {
        puts("Alokasi gagal\n");
        exit(1);
    }
    
    baru->data = x;
    baru->left = NULL;
    baru->right = NULL;

    if (root == NULL) {
        root = baru;
        return;
    }

    Tree *p = root;
    Tree *q = root;

    while (q != NULL && baru->data != p->data) {
        p = q;
        if (baru->data < p->data) {
            q = p->left;
        } else {
            q = p->right;
        }
    }

    if (baru->data == p->data) {
        free(baru);
        return;
    }

    if (baru->data < p->data) {
        p->left = baru;
    } else {
        p->right = baru;
    }
}

// Preorder Traversal (Root -> Left -> Right)
void preorder(Tree *node) {
    if (node != NULL) {
        printf("%d ", node->data);
        preorder(node->left);
        preorder(node->right);
    }
}

// Inorder Traversal (Left -> Root -> Right)
void inorder(Tree *node) {
    if (node != NULL) {
        inorder(node->left);
        printf("%d ", node->data);
        inorder(node->right);
    }
}

// Postorder Traversal (Left -> Right -> Root)
void postorder(Tree *node) {
    if (node != NULL) {
        postorder(node->left);
        postorder(node->right);
        printf("%d ", node->data);
    }
}

int searchWithLevel(Tree *node, int data, int level) {
    if (node == NULL) {
        return -1;
    } else if (data == node->data) {
        return level;
    } else if (data < node->data) {
        return searchWithLevel(node->left, data, level + 1);
    } else {
        return searchWithLevel(node->right, data, level + 1);
    }
}