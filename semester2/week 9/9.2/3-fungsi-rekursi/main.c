#include <stdio.h>

int rekursiFibonacci(int n);

int main() {
    int n;

    printf("Masukkan jumlah deret bilangan fibonacci          : ");
    scanf("%d", &n);

    printf("Hasil dari jumlah deret bilangan fibonacci adalah : ");
    for (int i = 0; i <= n; i++) {
        printf("%d ", rekursiFibonacci(i));
    }
    printf("\n");
    return 0;
}

int rekursiFibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return rekursiFibonacci(n - 1) + rekursiFibonacci(n - 2);
}