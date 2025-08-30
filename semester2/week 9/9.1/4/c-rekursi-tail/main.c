#include <stdio.h>

int faktorialRekursiTail(int n, int hasil);
int hitungFaktorialRekursi(int n);

int main() {
    int n;

    printf("Masukkan nilai n                 : ");
    scanf("%d", &n);

    printf("Hasil dari faktorial rekusi tail : %d\n", hitungFaktorialRekursi(n));

    return 0;
}

int faktorialRekursiTail(int n, int hasil) {
    if (n == 0) {
        return 1;
    }
    return n * faktorialRekursiTail(n - 1, hasil * n);
}

int hitungFaktorialRekursi(int n) {
    return faktorialRekursiTail(n, 1);
}
