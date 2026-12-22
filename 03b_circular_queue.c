#include <stdio.h>
#define CAPACITY 5

int items[CAPACITY];
int head = 0;    /* index of first element */
int count = 0;   /* number of elements */

void enqueue(int x)
{
    if (count == CAPACITY) {
        printf("\nQueue Overflow!\n");
        return;
    }
    items[(head + count) % CAPACITY] = x;
    count++;
    printf("\n%d inserted\n", x);
}

void dequeue(void)
{
    if (count == 0) {
        printf("\nQueue Underflow!\n");
        return;
    }
    printf("\n%d deleted\n", items[head]);
    head = (head + 1) % CAPACITY;
    count--;
}

void display(void)
{
    if (count == 0) {
        printf("\nQueue is empty\n");
        return;
    }
    printf("\nQueue (front to rear): ");
    for (int i = 0; i < count; i++)
        printf("%d ", items[(head + i) % CAPACITY]);
    printf("\n");
}

int main(void)
{
    int option = 0, num;

    do {
        printf("\n1.Insert 2.Delete 3.Display 4.Exit\n");
        printf("Choose an option: ");
        if (scanf("%d", &option) != 1)
            break;
        switch (option) {
        case 1:
            printf("Enter a number: ");
            if (scanf("%d", &num) == 1)
                enqueue(num);
            break;
        case 2: dequeue(); break;
        case 3: display(); break;
        case 4: break;
        default: printf("\nInvalid option\n");
        }
    } while (option != 4);

    return 0;
}
