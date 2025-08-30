#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 200

typedef struct TreeNode {
    char data;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    TreeNode* data[MAX];
    int count;
} stackTree;

TreeNode *root = NULL;

void inisialisasi(stackTree *s); // baris deklarasi dari stack
int operator(char pil);
int kosong(stackTree *s);
int penuh(stackTree *s);
void push(TreeNode *x, stackTree *s);
TreeNode* pop(stackTree *s);
TreeNode* infixToTree(char* infix);
void preorder(TreeNode *node); // baris deklarasi dari tree
void inorder(TreeNode *node);
void postorder(TreeNode *node);
TreeNode* alokasi(char data);

int main() {
    char jwb, input[50];
    
    puts("MEMBENTUK BINARY TREE DARI SEBUAH EKSPRESI ARITMATIKA");
    puts("DENGAN MEMANFAATKAN STRUKTUR DATA STACK\n");
    
    do {
        printf("Masukan ekspresi dalam notasi infix       : ");
        fgets(input, 50, stdin);
        input[strcspn(input, "\n")] = '\0';
        
        root = infixToTree(input);
        
        printf("\nHasil kunjungan secara PREORDER adalah    : ");
        preorder(root);
        printf("\nHasil kunjungan secara INORDER adalah     : ");
        inorder(root);
        printf("\nHasil kunjungan secara POSTORDER adalah   : ");
        postorder(root);
        
        printf("\n\nMau mencoba lagi? (y/t) : ");
        scanf(" %c", &jwb);
        getchar();
        puts("Program selesai...\n");
    } while (jwb == 'y' || jwb == 'Y');
    return 0;

    // do {
    //     printf("Masukan ekspresi dalam notasi infix       : ");
    //     fgets(input, 50, stdin);
    //     input[strcspn(input, "\n")] = '\0';
        
    //     root = infixToTree(input);
        
    //     printf("\nHasil kunjungan secara PREORDER adalah    : ");
    //     preorder(root);
    //     printf("\nHasil kunjungan secara INORDER adalah     : ");
    //     inorder(root);
    //     printf("\nHasil kunjungan secara POSTORDER adalah   : ");
    //     postorder(root);
        
    //     puts("\nProgram selesai...");
    // } while (0);
    return 0;
}

void inisialisasi(stackTree *s) {
    s->count = 0;
}

int kosong(stackTree *s) {
    return s->count == 0;
}

int penuh(stackTree *s) {
    return s->count == MAX;
}

void push(TreeNode *node, stackTree *s) {
    if (!penuh(s)) {
        s->data[s->count++] = node;
    }
}

TreeNode* pop(stackTree *s) {
    if (!kosong(s)) {
        return s->data[--s->count];
    }
    return NULL;
}

int operator(char pil) {
    if (pil == '^') {
        return 3;
    } else if (pil == '*' || pil == '/') {
        return 2;
    } else if (pil == '+' || pil == '-') {
        return 1;
    } else {
        return 0;
    }
}

TreeNode* infixToTree(char* infix) {
    stackTree operandStack, operatorStack;
    inisialisasi(&operandStack);
    inisialisasi(&operatorStack);
    
    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        
        if (ch == ' ') continue;
        
        if (isdigit(ch) || isalpha(ch)) {
            push(alokasi(ch), &operandStack);
        } else if (ch == '(') {
            push(alokasi(ch), &operatorStack);
        } else if (ch == ')') {
            while (!kosong(&operatorStack) && operatorStack.data[operatorStack.count-1]->data != '(') {
                TreeNode* op = pop(&operatorStack);
                op->right = pop(&operandStack);
                op->left = pop(&operandStack);
                push(op, &operandStack);
            }
            pop(&operatorStack);
        } else {
            while (!kosong(&operatorStack) && 
                operatorStack.data[operatorStack.count-1]->data != '(' &&
                operator(ch) <= operator(operatorStack.data[operatorStack.count-1]->data)) {
                TreeNode* op = pop(&operatorStack);
                op->right = pop(&operandStack);
                op->left = pop(&operandStack);
                push(op, &operandStack);
            }
            push(alokasi(ch), &operatorStack);
        }
    }
    
    while (!kosong(&operatorStack)) {
        TreeNode* op = pop(&operatorStack);
        op->right = pop(&operandStack);
        op->left = pop(&operandStack);
        push(op, &operandStack);
    }
    
    return pop(&operandStack);
}

TreeNode* alokasi(char data) {
    TreeNode *baru = (TreeNode *)malloc(sizeof(TreeNode));
    baru->data = data;
    baru->left = NULL;
    baru->right = NULL;
    return baru;
}

void preorder(TreeNode *node) {
    if (node != NULL) {
        printf("%c ", node->data);
        preorder(node->left);
        preorder(node->right);
    }
}

void inorder(TreeNode *node) {
    if (node != NULL) {
        if (node->left != NULL) {
            inorder(node->left);
        }
        printf("%c ", node->data);
        if (node->right != NULL) {
            inorder(node->right);
        }
    }
}

void postorder(TreeNode *node) {
    if (node != NULL) {
        postorder(node->left);
        postorder(node->right);
        printf("%c ", node->data);
    }
}
