#include <stdio.h>
#include <stdlib.h>

typedef struct node Tree;
struct node {
    int data;
    Tree *left;
    Tree *right;
};

Tree *root = NULL;

// Function prototypes
void alokasi(int x);
void inorder(Tree *node);
void preorder(Tree *node);
void postorder(Tree *node);

Tree *search(Tree *root, int data);
int searchWithLevel(Tree *node, int data, int level);
void tampil();

int main() {
    int defaultData[] = {50, 30, 70, 20, 40, 60, 80};
    int size = sizeof(defaultData) / sizeof(defaultData[0]);
    
    for (int i = 0; i < size; i++) {
        alokasi(defaultData[i]);
    }
    
    printf("Inorder traversal:\n");
    inorder(root);
    printf("\n\n");

    printf("Preorder traversal:\n");
    preorder(root);
    printf("\n\n");

    printf("Postorder traversal:\n");
    postorder(root);
    printf("\n\n");

    // 🔥 Uji pencarian dengan level
    int key = 40;
    int level = searchWithLevel(root, key, 1); // Mulai dari level 1 (root)
    if (level != -1) {
        printf("%d ditemukan di level %d\n", key, level);
    } else {
        printf("%d tidak ditemukan\n", key);
    }

    return 0;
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
        printf("%d ", node->data);      // Visit root
        preorder(node->left);          // Traverse left subtree
        preorder(node->right);         // Traverse right subtree
    }
}

// Inorder Traversal (Left -> Root -> Right)
void inorder(Tree *node) {
    if (node != NULL) {
        inorder(node->left);           // Traverse left subtree
        printf("%d ", node->data);     // Visit root
        inorder(node->right);          // Traverse right subtree
    }
}

// Postorder Traversal (Left -> Right -> Root)
void postorder(Tree *node) {
    if (node != NULL) {
        postorder(node->left);         // Traverse left subtree
        postorder(node->right);        // Traverse right subtree
        printf("%d ", node->data);     // Visit root
    }
}

// Search function implementation
Tree *search(Tree *node, int data) {
    if (node == NULL) {
        return NULL;
    } else if (data < node->data) {
        return search(node->left, data);
    } else if (data > node->data) {
        return search(node->right, data);
    } else {
        return node;
    }
}

int searchWithLevel(Tree *node, int data, int level) {
    if (node == NULL) {
        return -1; // Tidak ditemukan
    } else if (data == node->data) {
        return level; // Ditemukan, kembalikan level
    } else if (data < node->data) {
        return searchWithLevel(node->left, data, level + 1);
    } else {
        return searchWithLevel(node->right, data, level + 1);
    }
}