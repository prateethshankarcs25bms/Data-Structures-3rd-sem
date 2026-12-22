#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *next; };

struct node *push(struct node *head, int value)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) { printf("Memory allocation failed\n"); exit(1); }
    n->data = value;
    n->next = head;
    return n;
}

struct node *reverse(struct node *head)
{
    struct node *done = NULL;
    while (head) {
        struct node *rest = head->next;
        head->next = done;
        done = head;
        head = rest;
    }
    return done;
}

/* insertion sort by relinking nodes */
struct node *sort(struct node *head)
{
    struct node *sorted = NULL;
    while (head) {
        struct node *cur = head, **link = &sorted;
        head = head->next;
        while (*link && (*link)->data <= cur->data) link = &(*link)->next;
        cur->next = *link;
        *link = cur;
    }
    return sorted;
}

struct node *concat(struct node *a, struct node *b)
{
    struct node **link = &a;
    while (*link) link = &(*link)->next;
    *link = b;
    return a;
}

void display(const char *label, struct node *head)
{
    printf("%s: ", label);
    for (; head; head = head->next) printf("%d -> ", head->data);
    printf("NULL\n");
}

struct node *readList(int which)
{
    struct node *head = NULL;
    int n, x;
    printf("Number of nodes in list %d: ", which);
    if (scanf("%d", &n) != 1) exit(1);
    printf("Values: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &x) != 1) exit(1);
        head = push(head, x);
    }
    return reverse(head);   /* keep the order entered */
}

int main(void)
{
    struct node *a = readList(1);
    struct node *b = readList(2);
    display("List 1", a);
    display("List 2", b);
    a = reverse(a);
    display("Reversed list 1", a);
    b = sort(b);
    display("Sorted list 2", b);
    display("Concatenated", concat(a, b));
    return 0;
}
