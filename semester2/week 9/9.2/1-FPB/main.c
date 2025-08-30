#include <stdio.h>

int fpb(int a, int b);

int main() {
    int x, y;

    printf("Masukkan bilangan 1 : ");
    scanf("%d", &x);

    printf("Masukkan bilangan 2 : ");
    scanf("%d", &y);

    printf("Hasil dari FPB %d dan %d adalah %d\n", x, y, fpb(x, y));
}

int fpb(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return fpb(b, a % b);
    }
}