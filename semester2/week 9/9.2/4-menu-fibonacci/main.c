#include <stdio.h>

void iterasiFibonacci(int n);
int rekursiFibonacci(int n);

void menu();

int main (){
    menu();
    return 0;
}

void menu() {
    int n, pil;

    do {
        puts("=== PILIH MENU FIBONACCI ===");
        puts("1. Fibonacci Iterasi");
        puts("2. Fibonacci Rekursi");
        puts("3. Exit");

        printf("Masukkan pilihan : ");
        scanf("%d", &pil);

        printf("\n");

        switch (pil) {
            case 1:
                printf("Masukkan nilai n             : ");
                scanf("%d", &n);

                printf("Nilai dari fibonacci iterasi : ");
                iterasiFibonacci(n);
                break;
            case 2:
                printf("Masukkan nilai n              : ");
                scanf("%d", &n);

                printf("Nilai dari fibonaacci rekursi : %d\n", rekursiFibonacci(n));
                break;
            case 3:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan tidak valid\n");
        }

        printf("\n");

    } while (pil != 3);
}

void iterasiFibonacci(int n) {
    int a = 0, b = 1, c;

    for (int i = 0; i <= n; i++) {
        printf(" %d ", a);
        c = a + b;
        a = b;
        b = c;
    }
    printf("\n");
}

int rekursiFibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return rekursiFibonacci(n - 1) + rekursiFibonacci(n - 2);
}