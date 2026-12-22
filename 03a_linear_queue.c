#include <stdio.h>
#define CAPACITY 5

int items[CAPACITY];
int head = 0;   /* index of first element */
int tail = 0;   /* index of next free slot */

void enqueue(int x)
{
    if (tail == CAPACITY) {
        printf("\nQueue Overflow!\n");
        return;
    }
    items[tail++] = x;
    printf("\n%d inserted\n", x);
}

void dequeue(void)
{
    if (head == tail) {
        printf("\nQueue Underflow!\n");
        return;
    }
    printf("\n%d deleted\n", items[head++]);

    if (head == tail)           /* queue emptied: reuse the array */
        head = tail = 0;
}

void display(void)
{
    if (head == tail) {
        printf("\nQueue is empty\n");
        return;
    }
    printf("\nQueue (front to rear): ");
    for (int i = head; i < tail; i++)
        printf("%d ", items[i]);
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
