#include <stdio.h>

void cetakMaju(int n);

int main() {
    int n;

    printf("Masukkan data rekursi: ");
    scanf("%d", &n);
    cetakMaju(n);

    puts(" ");
    return 0;
}

void cetakMaju(int n) {
    if (n < 0) {
        return;
    }
    cetakMaju(n - 1);
    printf("%d ", n);
}