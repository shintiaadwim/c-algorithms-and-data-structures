#include <stdio.h>
#include <time.h>

long long faktorialIterasi(int n);
long long faktorialRekursi(int n);
long long faktorialRekursiTail(int n, long long hasil);
void menu();

int main (){
    menu();
    return 0;
}

void menu() {
    int n, pil;
    time_t time1, time2;
    long int waktuKomputasi;

    do {
        puts("=== PILIH MENU FAKTORIAL ===");
        puts("1. Faktorial Iterasi");
        puts("2. Faktorial Rekursi");
        puts("3. Faktorial Rekursi Tail");
        puts("4. Exit");

        printf("Masukkan pilihan : ");
        scanf("%d", &pil);

        printf("\n");

        
        time(&time1);
        switch (pil) {
            case 1:
                printf("Masukkan nilai n : ");
                scanf("%d", &n);

                printf("Nilai dari faktorial iterasi : ");
                long long hasil = faktorialIterasi(n);
                printf(" = %I64d\n", hasil);
                break;
            case 2:
                printf("Masukkan nilai n : ");
                scanf("%d", &n);

                printf("Nilai dari faktorial rekursi : %I64d\n", faktorialRekursi(n));
                break;
            case 3:
                printf("Masukkan nilai n : ");
                scanf("%d", &n);

                printf("Nilai dari faktorial rekursi tail : %I64d\n", faktorialRekursiTail(n, 1));
                break;
            case 4:
                printf("Program keluar...\n");
                break;
            default:
                printf("Pilihan tidak valid\n");
        }

        if (pil >= 1 && pil <= 3) {
            time(&time2);
            waktuKomputasi = difftime(time2, time1);
            printf("Waktu komputasi              : %ld detik\n", waktuKomputasi);
        }

        printf("\n");

    } while (pil != 4);
}

long long faktorialIterasi(int n) {
    long long hasil = 1;
    for (int i = 1; i <= n; i++) {
        hasil *= i;
        printf("%d", i);
        if (i < n) {
            printf(" x ");
        }
    }
    return hasil;
}

long long faktorialRekursi(int n) {
    if (n == 0) {
        return 1;
    }
    return n * faktorialRekursi(n - 1);
}

long long faktorialRekursiTail(int n, long long hasil) {
    if (n == 0) {
        return hasil;
    }
    return faktorialRekursiTail(n - 1, hasil * n);
}
