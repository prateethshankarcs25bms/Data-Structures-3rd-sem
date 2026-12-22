#include <stdio.h>
#include <stdlib.h>

struct node { int data; struct node *left, *right; };
enum order { PRE, IN, POST };

/* iterative insert; duplicates are ignored */
void insert(struct node **root, int value)
{
    while (*root) {
        if (value == (*root)->data) return;
        root = value < (*root)->data ? &(*root)->left : &(*root)->right;
    }
    *root = calloc(1, sizeof **root);
    if (*root == NULL) { printf("Memory allocation failed\n"); exit(1); }
    (*root)->data = value;
}

void traverse(const struct node *t, enum order o)
{
    if (t == NULL) return;
    if (o == PRE) printf("%d ", t->data);
    traverse(t->left, o);
    if (o == IN) printf("%d ", t->data);
    traverse(t->right, o);
    if (o == POST) printf("%d ", t->data);
}

void show(const char *label, const struct node *root, enum order o)
{
    printf("%s: ", label);
    traverse(root, o);
    printf("\n");
}

int main(void)
{
    struct node *root = NULL;
    int ch = 0, value;
    printf("1.Insert 2.Traverse 3.Display 4.Exit\n");
    do {
        printf("\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        switch (ch) {
        case 1:
            printf("Value: ");
            if (scanf("%d", &value) == 1) insert(&root, value);
            break;
        case 2:
            show("In-order", root, IN);
            show("Pre-order", root, PRE);
            show("Post-order", root, POST);
            break;
        case 3: show("Tree elements", root, IN); break;
        case 4: break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 4);
    return 0;
}
