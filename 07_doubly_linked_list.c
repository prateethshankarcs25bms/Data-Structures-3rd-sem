#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *prev, *next; };
struct node *head = NULL, *tail = NULL;

/* insert before 'at'; at == NULL means append at the end */
void insertBefore(struct node *at, int value)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) { printf("Memory allocation failed\n"); exit(1); }
    n->data = value;
    n->next = at;
    n->prev = at ? at->prev : tail;
    if (n->prev) n->prev->next = n; else head = n;
    if (at) at->prev = n; else tail = n;
}

struct node *find(int key)
{
    struct node *p = head;
    while (p && p->data != key) p = p->next;
    return p;
}

void deleteValue(int key)
{
    struct node *p = find(key);
    if (p == NULL) { printf("Node not found\n"); return; }
    if (p->prev) p->prev->next = p->next; else head = p->next;
    if (p->next) p->next->prev = p->prev; else tail = p->prev;
    free(p);
    printf("Deleted\n");
}

void display(void)
{
    if (head == NULL) { printf("List is empty\n"); return; }
    printf("NULL");
    for (struct node *p = head; p; p = p->next) printf(" <-> %d", p->data);
    printf(" <-> NULL\n");
}

int main(void)
{
    int ch = 0, value, key;
    printf("1.Insert end 2.Insert left of node          3.Delete value    4.Display   5.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        switch (ch) {
        case 1:
            printf("Value: ");
            if (scanf("%d", &value) == 1) insertBefore(NULL, value);
            break;
        case 2:
            printf("New value and key: ");
            if (scanf("%d %d", &value, &key) == 2) {
                struct node *at = find(key);
                if (at) insertBefore(at, value);
                else printf("Node not found\n");
            }
            break;
        case 3:
            printf("Value to delete: ");
            if (scanf("%d", &key) == 1) deleteValue(key);
            break;
        case 4: display(); break;
        case 5: break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 5);
    return 0;
}
