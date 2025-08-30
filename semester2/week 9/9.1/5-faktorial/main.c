#include <stdio.h>
#include <time.h>

int faktorialRekursi(int n);
int permutasi(int n, int r);
int kombinasi(int n, int r);

int main() {
    int n, r;

    printf("Masukkan nilai n      : ");
    scanf("%d", &n);
    printf("Masukkan banyak objek : ");
    scanf("%d", &r);

    printf("Permutasi dari %d untuk objek %d = %d\n", n, r, permutasi(n, r));
    printf("Kombinasi dari %d untuk objek %d = %d\n", n, r, kombinasi(n, r));

    return 0;
}

int faktorialRekursi(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * faktorialRekursi(n - 1);
}

int permutasi(int n, int r) {
    return faktorialRekursi(n) / faktorialRekursi(n - r);
}

int kombinasi(int n, int r) {
    return faktorialRekursi(n) / (faktorialRekursi(r) * faktorialRekursi(n - r));
}
