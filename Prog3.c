/* ============================================================
   EXPERIMENT 3: POSTFIX EXPRESSION EVALUATION
   Compile: gcc exp3.c -o exp3 -lm
   Single-digit operands; operators + - * / ^
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

int values[MAX], top3 = -1;

void pushVal(int x) { values[++top3] = x; }
int popVal() { return values[top3--]; }

int evaluatePostfix(char exp[]) {
    top3 = -1;

    for (int i = 0; exp[i] != '\0'; i++) {
        char c = exp[i];

        if (isspace((unsigned char)c)) continue;

        if (isdigit((unsigned char)c)) {
            pushVal(c - '0');
        } else if (c == '+' || c == '-' || c == '*' ||
                   c == '/' || c == '^') {
            if (top3 < 1) {
                printf("Insufficient operands!\n");
                return 0;
            }

            int a = popVal();
            int b = popVal();

            switch (c) {
                case '+': pushVal(b + a); break;
                case '-': pushVal(b - a); break;
                case '*': pushVal(b * a); break;
                case '/':
                    if (a == 0) {
                        printf("Division by zero!\n");
                        return 0;
                    }
                    pushVal(b / a);
                    break;
                case '^': pushVal((int)pow(b, a)); break;
            }
        } else {
            printf("Invalid character!\n");
            return 0;
        }
    }

    if (top3 != 0) {
        printf("Invalid postfix expression!\n");
        return 0;
    }

    printf("Result: %d\n", popVal());
    return 1;
}

int main() {
    char exp[MAX];
    printf("Enter postfix expression: ");
    scanf("%99s", exp);
    evaluatePostfix(exp);
    return 0;
}
