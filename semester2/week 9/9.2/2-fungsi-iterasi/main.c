#include <stdio.h>

void iterasiFibonacci(int n);

int main() {
    int n;

    printf("Masukkan jumlah deret bilangan fibonacci          : ");
    scanf("%d", &n);

    iterasiFibonacci(n);
    return 0;
}

void iterasiFibonacci(int n) {
    int a = 0, b = 1, c;

    printf("Hasil dari jumlah deret bilangan fibonacci adalah : ");

    for (int i = 0; i <= n; i++) {
        printf(" %d ", a);
        c = a + b;
        a = b;
        b = c;
    }
    printf("\n");
}