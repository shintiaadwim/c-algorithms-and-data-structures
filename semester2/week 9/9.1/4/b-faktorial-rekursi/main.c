#include <stdio.h>

int faktorialRekursi(int n);

int main() {
    int n;

    printf("Masukkan nilai n            : ");
    scanf("%d", &n);

    printf("Hasil dari faktorial rekusi : %d\n", faktorialRekursi(n));

    return 0;
}

int faktorialRekursi(int n) {
    if (n == 0) {
        return 1;
    }
    return n * faktorialRekursi(n - 1);
}
