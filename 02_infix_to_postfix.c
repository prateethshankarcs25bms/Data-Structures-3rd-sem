#include <stdio.h>
#include <ctype.h>
#define LIMIT 100

char opStack[LIMIT];
int sp = 0;

int precedence(char op)
{
    switch (op) {
    case '^': return 3;
    case '*':
    case '/': return 2;
    case '+':
    case '-': return 1;
    default: return 0;         /* '(' */
    }
}

void convert(const char *in, char *out)
{
    int j = 0;

    for (int i = 0; in[i] != '\0'; i++) {
        char c = in[i];

        if (isalnum((unsigned char)c)) {
            out[j++] = c;
        } else if (c == '(') {
            opStack[sp++] = c;
        } else if (c == ')') {
            while (sp > 0 && opStack[sp - 1] != '(')
                  out[j++] = opStack[--sp];
            if (sp > 0)
                  sp--;            /* discard '(' */
        } else {
            /* '^' is right associative */
            while (sp > 0 &&
                     (precedence(opStack[sp - 1]) > precedence(c) ||
                      (precedence(opStack[sp - 1]) == precedence(c) && c != '^')))
                  out[j++] = opStack[--sp];
            opStack[sp++] = c;
        }
    }

    while (sp > 0)
        out[j++] = opStack[--sp];
    out[j] = '\0';
}

int main(void)
{
    char infix[LIMIT], postfix[LIMIT];

    printf("Enter a valid infix expression: ");
    if (scanf("%99s", infix) != 1)
        return 1;

    convert(infix, postfix);
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
