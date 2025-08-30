#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct root Tree;
struct root {
    char data;
    Tree *left;
    Tree *right;
};

void modify_bst(int arr[], int n, int x);
void inorder(Tree *root);
void sisip(Tree **root, char x);
Tree* bentuk(char x);
Tree* cari(Tree *root, char x);

int main() {
    Tree* root = NULL;
    char data[100];
    int i = 0;

    printf("Masukkan data : ");
    fflush(stdin);
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = '\0';

    while (data[i] != '\0') {
        if (data[i] != ' ') {
            sisip(&root, data[i]);
        }
        i++;
    }
    
    printf("Hasil kunjungan secara INORDER adalah : ");
    inorder(root);

    return 0;
}

Tree* bentuk(char x) {
    Tree *baru = (Tree *)malloc(sizeof(Tree));
    if (baru == NULL) {
        puts("Alokasi gagal\n");
        exit(1);
    }

    baru->data = x;
    baru->left = NULL;
    baru->right = NULL;
    return baru;
}

void modify_bst(int arr[], int n, int x) {

}

void inorder(Tree *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

void sisip(Tree **root, char x) {
    if (*root == NULL) {
        *root = bentuk(x);
    } else if (x < (*root)->data) {
        sisip(&((*root)->left), x);
    } else if (x > (*root)->data) {
        sisip(&((*root)->right), x);
    }
}


Tree* cari(Tree *root, char x) {
    if (root == NULL) {
        return NULL;
    } else if (x == root->data) {
        return root;
    } else if (x < root->data) {
        return cari(root->left, x);
    } else {
        return cari(root->right, x);
    }
}