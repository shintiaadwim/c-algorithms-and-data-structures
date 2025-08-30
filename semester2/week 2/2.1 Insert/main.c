#include <stdio.h>
#include <stdlib.h>

typedef struct simpul Node;
struct simpul
{
    int data;
    Node *next;
};
Node *head = NULL, *p;

void alokasi();
void insertAwal();
void insertAkhir();
void insertAfter();
void insertBefore();
void tampil();
void menu();

int main()
{
    menu();
    return 0;
}

void menu()
{
    int pil;
    do
    {
        printf("\nMenu Insert : \n");
        printf("1. Insert Awal\n");
        printf("2. Insert Akhir\n");
        printf("3. Insert Before\n");
        printf("4. Insert After\n");
        printf("5. Tampil\n");
        printf("6. Exit\n");

        printf("Masukkan Pilihan Anda : ");
        scanf("%d", &pil);

        switch (pil)
        {
        case 1:
            alokasi();
            insertAwal();
            tampil();
            break;
        case 2:
            alokasi();
            insertAkhir();
            tampil();
            break;
        case 3:
            if (head == NULL)
            {
                printf("SLL masih kosong, tidak bisa insert after\n");
            }
            else
            {
                alokasi();
                insertAfter();
                tampil();
            }
            break;
        case 4:
            if (head == NULL)
            {
                printf("SLL masih kosong, tidak bisa insert before\n");
            }
            else
            {
                alokasi();
                insertBefore();
                tampil();
            }
            break;
        case 5:
            tampil();
            break;
        case 6:
            printf("Program keluar...\n");
            break;
        default:
            printf("Pilihan salah\n");
        }
    } while (pil != 6);
}

void tampil()
{
    Node *cetak;

    if (head == NULL)
    {
        printf("SLL masih kosong\n");
        return;
    }

    puts("\nData yang ada dalam SLL: ");
    cetak = head;
    while (cetak != NULL)
    {
        printf("%d ", cetak->data);
        cetak = cetak->next;
    }
    printf("\n");
}

void alokasi()
{
    int x;

    printf("Masukkan data: ");
    scanf("%d", &x);

    p = (Node *)malloc(sizeof(Node));
    if (p == NULL)
    {
        puts("Alokasi gagal\n");
        exit(1);
    }
    else
    {
        p->data = x;
        p->next = NULL;
    }
}

void insertAwal()
{
    if (head != NULL)
    {
        p->next = head;
    }
    head = p;
}

void insertAkhir()
{
    Node *tail;

    if (head == NULL)
    {
        head = p;
    }
    else
    {
        tail = head;
        while (tail->next != NULL)
        {
            tail = tail->next;
        }
        tail->next = p;
        tail = tail->next;
    }
}

void insertAfter()
{
    Node *after;
    int key;

    printf("sisipkan setelah node ke berapa: ");
    scanf("%d", &key);

    after = head;
    while (after->data != key)
    {
        if (after->next == NULL)
        {
            printf("%d tidak ada dalam SLL\n", key);
            return;
        }
        else
        {
            after = after->next;
        }
    }
    p->next = after->next;
    after->next = p;
}

void insertBefore()
{
    Node *bef, *pbef;
    int key;

    printf("sisipkan sebelum node ke berapa: ");
    scanf("%d", &key);

    if (head->data == key)
    {
        insertAwal();
        return;
    }

    bef = head;
    while (bef->data != key)
    {
        if (bef->next == NULL)
        {
            printf("%d tidak ada dalam SLL\n", key);
            return;
        }
        else
        {
            pbef = bef;
            bef = bef->next;
        }
    }
    p->next = bef;
    pbef->next = p;
}