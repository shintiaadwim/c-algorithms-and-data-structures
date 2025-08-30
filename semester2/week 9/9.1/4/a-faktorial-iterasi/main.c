#include <stdio.h>

int faktorialIterasi(int n);

int main() {
    int n;

    printf("Masukkan nilai n             : ");
    scanf("%d", &n);

    printf("Hasil dari faktorial iterasi : ");
    int hasil = faktorialIterasi(n);
    printf(" = %d\n", hasil);

    return 0;
}

int faktorialIterasi(int n) {
    int hasil = 1;
    
    for (int i = 1; i <= n; i++) {
        hasil *= i;
        printf("%d", i);
        if (i < n) {
            printf(" x ");
        }
    }

    return hasil;
}
