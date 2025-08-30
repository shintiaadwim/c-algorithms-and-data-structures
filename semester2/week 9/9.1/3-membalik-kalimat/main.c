#include <stdio.h>
#include <string.h>

void flip(char *str, int x);

int main() {
    char kalimat[] = "ALGORITMA";

    printf("Masukkan kalimat       : ");
    scanf("%c", kalimat);

    int panjang = strlen(kalimat);

    printf("Hasil setelah di balik : ");
    flip(kalimat, panjang -1);

    puts(" ");
    return 0;
}

void flip(char *str, int x) {
    if (x < 0) {
        return;
    }
    printf("%c", str[x]);
    flip(str, x - 1);
}