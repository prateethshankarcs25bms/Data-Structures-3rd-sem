#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *next; };
struct list { struct node *front, *rear; };

struct list stack = {NULL, NULL}, queue = {NULL, NULL};

struct node *makeNode(int x)
{
    struct node *n = malloc(sizeof *n);
    if (n == NULL) { printf("Memory allocation failed\n"); exit(1); }
    n->data = x;
    n->next = NULL;
    return n;
}

void push(int x)
{
    struct node *n = makeNode(x);
    n->next = stack.front;
    stack.front = n;
}

void enqueue(int x)
{
    struct node *n = makeNode(x);
    if (queue.front == NULL) queue.front = n;
    else queue.rear->next = n;
    queue.rear = n;
}

/* pop and dequeue both remove from the front */
void removeFront(struct list *l, const char *name)
{
    struct node *t = l->front;
    if (t == NULL) { printf("%s underflow\n", name); return; }
    printf("%d removed from %s\n", t->data, name);
    l->front = t->next;
    free(t);
}

void peek(struct list *l, const char *name)
{
    if (l->front == NULL) printf("%s is empty\n", name);
    else printf("Front of %s: %d\n", name, l->front->data);
}

void display(struct list *l, const char *name)
{
    if (l->front == NULL) { printf("%s is empty\n", name); return; }
    printf("%s: ", name);
    for (struct node *p = l->front; p; p = p->next) printf("%d ", p->data);
    printf("\n");
}

int main(void)
{
    int ch = 0, x;
    printf("1.Push 2.Pop 3.Peek stack 4.Show stack\n");
    printf("5.Enqueue 6.Dequeue 7.Peek queue 8.Show queue          9.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        if (ch == 1 || ch == 5) {
            printf("Value: ");
            if (scanf("%d", &x) != 1) break;
        }
        switch (ch) {
        case 1: push(x); break;
        case 2: removeFront(&stack, "Stack"); break;
        case 3: peek(&stack, "Stack"); break;
        case 4: display(&stack, "Stack"); break;
        case 5: enqueue(x); break;
        case 6: removeFront(&queue, "Queue"); break;
        case 7: peek(&queue, "Queue"); break;
        case 8: display(&queue, "Queue"); break;
        case 9: break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 9);
    return 0;
}
