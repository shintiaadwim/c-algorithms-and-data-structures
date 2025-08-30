#include <stdio.h>

void cetakMundur(int n);

int main() {
    int n;

    printf("Masukkan data rekursi: ");
    scanf("%d", &n);
    cetakMundur(n);

    puts(" ");
    return 0;
}

void cetakMundur(int n) {
    if (n < 0) {
        return;
    }
    printf("%d ", n);
    cetakMundur(n -1);
}