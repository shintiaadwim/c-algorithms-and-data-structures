#include <stdio.h>
#include <stdlib.h> 

typedef struct {
    int d, m, y;
} Date;

main(){
    Date day1, day2;

    printf("Masukkan day1 : ");
    scanf("%d-%d-%d", &day1.d, &day1.m, &day1.y);
    printf("Masukkan day2 : ");
    scanf("%d-%d-%d", &day2.d, &day2.m, &day2.y);

    if (sameday(day1, day2))
        printf("\nIt is the same day\n");
    else
        printf("\nIt is not the same day\n");
}

int sameday(Date day1, Date day2){
    if (day1.d == day2.d && day1.m == day2.m && day1.y == day2.y)
        return 1;
    else
        return 0;
}