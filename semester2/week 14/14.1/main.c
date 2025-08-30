#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct root Tree;
struct root {
    char data;
    Tree *left;
    Tree *right;
};

void inorder(Tree *root);
void preorder(Tree *root);
void postorder(Tree *root);
void sisip(Tree **root, char x);
int menu_kunjungan();
Tree* bentuk(char x);
Tree* cari(Tree *root, char x);

int main() {
    Tree* root = NULL;
    char data[100], ulang;
    int i = 0;

    printf("MEMBENTUK & MENGUNJUNGI SEBUAH BINARY TREE\n");

    printf("Ketikkan sekumpulam data/infonya, pisahkan dgn spasi : ");
    fflush(stdin);
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = '\0';

    while (data[i] != '\0') {
        if (data[i] != ' ') {
            sisip(&root, data[i]);
        }
        i++;
    }

    do {
        int pil = menu_kunjungan();
        switch (pil) {
            case 1:
                printf("Hasil kunjungan secara PREORDER adalah : ");
                preorder(root);
                break;
            case 2:
                printf("Hasil kunjungan secara INORDER adalah : ");
                inorder(root);
                break;
            case 3:
                printf("Hasil kunjungan secara POSTORDER adalah : ");
                postorder(root);
                break;
            default:
                printf("Pilihan tidak valid\n");
        }

        printf("\nMencoba mode yang lain [y/t]? : ");
        scanf(" %c", &ulang);
    } while (ulang == 'y' || ulang == 'Y');

    do {
        char cari_data;
        printf("\nMencari data dalam tree...");
        printf("\nMasukkan data yang ingin dicari : ");
        scanf(" %c", &cari_data);

        Tree* hasil = cari(root, cari_data);
        if (hasil != NULL) {
            printf("'%c' ADA dalam tree.\n", cari_data);
        } else {
            printf("'%c' TIDAK ADA dalam tree.\n", cari_data);
        }

        printf("\nMau mencari data yang lain [y/t]? : ");
        scanf(" %c", &ulang);
    } while (ulang == 'y' || ulang == 'Y');

    puts("Penelusuran tree selesai...\n");

    return 0;
}

int menu_kunjungan() {
    int pil;

    puts("\nPilih Mode Penelusuran Tree");
    puts("1. Preorder");
    puts("2. Inorder");
    puts("3. PostOrder");
    printf("Pilihan Anda [1/2/3]: ");
    scanf("%d", &pil);

    return pil;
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


void sisip(Tree **root, char x) {
    if (*root == NULL) {
        *root = bentuk(x);
    } else if (x < (*root)->data) {
        sisip(&((*root)->left), x);
    } else if (x > (*root)->data) {
        sisip(&((*root)->right), x);
    }
}

// Preorder Traversal (Root -> Left -> Right)
void preorder(Tree *root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder Traversal (Left -> Root -> Right)
void inorder(Tree *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

// Postorder Traversal (Left -> Right -> Root)
void postorder(Tree *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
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