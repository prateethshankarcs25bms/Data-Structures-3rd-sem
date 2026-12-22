#include <stdio.h>
#include <stdlib.h>
#define EMPTY -1

/* linear probing; returns 0 if the table is full */
int insert(int *table, int m, int key)
{
    for (int step = 0; step < m; step++) {
        int slot = (key % m + step) % m;
        if (table[slot] == EMPTY) {
            table[slot] = key;
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    int n, m, key;
    printf("Number of employee records (N): ");
    if (scanf("%d", &n) != 1) return 1;
    printf("Hash table size (m): ");
    if (scanf("%d", &m) != 1 || m < 1) return 1;

    int *table = malloc(m * sizeof *table);
    if (table == NULL) return 1;
    for (int i = 0; i < m; i++) table[i] = EMPTY;

    printf("Enter the 4-digit keys:\n");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &key) != 1) break;
        if (!insert(table, m, key)) {
            printf("Hash table is full; cannot insert %d\n", key);
            break;
        }
    }

    printf("\nHash table:\n");
    for (int i = 0; i < m; i++) {
        if (table[i] == EMPTY) printf("T[%d] --> empty\n", i);
        else printf("T[%d] --> %d\n", i, table[i]);
    }
    free(table);
    return 0;
}
