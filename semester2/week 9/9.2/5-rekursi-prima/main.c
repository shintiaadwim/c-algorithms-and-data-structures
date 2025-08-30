#include <stdio.h>
#include <math.h>

int rekursiPrima(int n, int i);

int main() {
    int n;

    printf("Masukkan bilangan prima : ");
    scanf("%d", &n);

    if (rekursiPrima(n, 2)) {
        printf("%d adalah bilangan prima\n", n);
    } else {
        printf("%d bukan bilangan prima\n", n);
    }

    printf("\n");
    return 0;
}

int rekursiPrima(int n, int i) {
    if (n <= 2) {
        return (n == 2);
    }

    if (n % i == 0) {
        return 0;
    }

    if (i * i > n) {
        return 1;
    }
    return rekursiPrima(n, i + 1);
}