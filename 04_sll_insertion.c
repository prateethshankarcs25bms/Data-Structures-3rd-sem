#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *next; };
struct node *head = NULL;

/* insert at 1-based position; returns 0 if position is invalid */
int insertAt(int value, int pos)
{
    struct node **link = &head;
    if (pos < 1) return 0;
    for (int i = 1; i < pos; i++) {
        if (*link == NULL) return 0;
        link = &(*link)->next;
    }
    struct node *n = malloc(sizeof *n);
    if (n == NULL) { printf("Memory allocation failed\n"); exit(1); }
    n->data = value;
    n->next = *link;
    *link = n;
    return 1;
}

int length(void)
{
    int len = 0;
    for (struct node *p = head; p; p = p->next) len++;
    return len;
}

void display(void)
{
    if (head == NULL) { printf("List is empty\n"); return; }
    for (struct node *p = head; p; p = p->next)
        printf("%d -> ", p->data);
    printf("NULL\n");
}

int main(void)
{
    int ch = 0, value, pos;
    do {
       printf("\n1.Insert first   2.Insert last   3.Insert at position   4.Display   5.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch >= 1 && ch <= 3) {
            printf("Value: ");
            if (scanf("%d", &value) != 1) break;
            if (ch == 1) pos = 1;
            else if (ch == 2) pos = length() + 1;
            else {
                 printf("Position: ");
                if (scanf("%d", &pos) != 1) break;
            }
            if (!insertAt(value, pos)) printf("Invalid position\n");
        } else if (ch == 4) display();
        else if (ch != 5) printf("Invalid choice\n");
    } while (ch != 5);
    return 0;
}
