#include <stdio.h>
#define CAPACITY 10

int items[CAPACITY];
int count = 0;

int isFull(void) { return count == CAPACITY; }
int isEmpty(void) { return count == 0; }

void push(int x)
{
    if (isFull()) {
        printf("\nStack Overflow! Cannot push %d\n", x);
        return;
    }
    items[count++] = x;
    printf("\n%d pushed successfully\n", x);
}

void pop(void)
{
    if (isEmpty()) {
        printf("\nStack Underflow! Nothing to pop\n");
        return;
    }
    printf("\n%d popped\n", items[--count]);
}

void display(void)
{
    if (isEmpty()) {
        printf("\nStack is empty\n");
        return;
    }
    printf("\nStack (top to bottom):\n");
    for (int i = count - 1; i >= 0; i--)
        printf("%d\n", items[i]);
}

int main(void)
{
    int option = 0, num;

    do {
        printf("\n1.Push 2.Pop 3.Display 4.Exit\n");
        printf("Choose an option: ");
        if (scanf("%d", &option) != 1)
            break;

        switch (option) {
        case 1:
            printf("Enter a number: ");
            if (scanf("%d", &num) == 1)
                push(num);
            break;
        case 2: pop(); break;
        case 3: display(); break;
        case 4: break;
        default: printf("\nInvalid option\n");
        }
    } while (option != 4);

    return 0;
}
