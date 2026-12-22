#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *next; };
struct node *head = NULL;

void insertFirst(int value)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) { printf("Memory allocation failed\n"); exit(1); }
    n->data = value;
    n->next = head;
    head = n;
}

/* unlink and free the node that *link points to */
void removeNode(struct node **link)
{
    struct node *victim = *link;
    *link = victim->next;
    printf("%d deleted\n", victim->data);
    free(victim);
}

void deleteFirst(void)
{
    if (head == NULL) { printf("List is empty\n"); return; }
    removeNode(&head);
}

void deleteLast(void)
{
    if (head == NULL) { printf("List is empty\n"); return; }
    struct node **link = &head;
    while ((*link)->next) link = &(*link)->next;
    removeNode(link);
}

void deletePosition(int pos)
{
    struct node **link = &head;
    for (int i = 1; i < pos && *link; i++) link = &(*link)->next;
    if (pos < 1 || *link == NULL) { printf("Invalid position\n"); return; }
    removeNode(link);
}

void deleteValue(int key)
{
    struct node **link = &head;
    while (*link && (*link)->data != key) link = &(*link)->next;
    if (*link == NULL) { printf("%d not found\n", key); return; }
    removeNode(link);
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
    int ch = 0, x;
    printf("1.Insert   2.Delete first   3.Delete last   4.Delete position   5.Delete value   6.Display   7.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 1 || ch == 4 || ch == 5) {
            printf("Enter number: ");
            if (scanf("%d", &x) != 1) break;
        }
        switch (ch) {
        case 1: insertFirst(x); break;
        case 2: deleteFirst(); break;
        case 3: deleteLast(); break;
        case 4: deletePosition(x); break;
        case 5: deleteValue(x); break;
        case 6: display(); break;
        case 7: break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 7);
    return 0;
}
