/* ============================================================
   EXPERIMENT 2: CALCULATOR (INFIX TO POSTFIX)
   Supports operands, + - * / ^ and parentheses.
   ============================================================ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char ops[MAX];
int top2 = -1;

void pushOp(char c) { ops[++top2] = c; }
char popOp() { return ops[top2--]; }
char peekOp() { return ops[top2]; }

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

void infixToPostfix(char infix[]) {
    char postfix[MAX];
    int j = 0;
    top2 = -1;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isspace((unsigned char)c)) continue;

        if (isalnum((unsigned char)c)) {
            postfix[j++] = c;
        } else if (c == '(') {
            pushOp(c);
        } else if (c == ')') {
            while (top2 != -1 && peekOp() != '(')
                postfix[j++] = popOp();

            if (top2 != -1 && peekOp() == '(')
                popOp();
            else {
                printf("Mismatched parentheses!\n");
                return;
            }
        } else if (c == '+' || c == '-' || c == '*' ||
                   c == '/' || c == '^') {
            while (top2 != -1 && peekOp() != '(' &&
                   (precedence(peekOp()) > precedence(c) ||
                   (precedence(peekOp()) == precedence(c) &&
                    c != '^'))) {
                postfix[j++] = popOp();
            }
            pushOp(c);
        } else {
            printf("Invalid character!\n");
            return;
        }
    }

    while (top2 != -1) {
        if (peekOp() == '(') {
            printf("Mismatched parentheses!\n");
            return;
        }
        postfix[j++] = popOp();
    }

    postfix[j] = '\0';
    printf("Postfix expression: %s\n", postfix);
}

int main() {
    char infix[MAX];
    printf("Enter infix expression: ");
    scanf("%99s", infix);
    infixToPostfix(infix);
    return 0;
}
