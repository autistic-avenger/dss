/* ============================================================
   EXPERIMENT 1: BARBELL LOADING SYSTEM (STACK)
   ============================================================ */
#include <stdio.h>
#define MAX 10

int stack[MAX], top = -1;

void push() {
    int plate;
    if (top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    printf("Enter plate weight: ");
    scanf("%d", &plate);
    stack[++top] = plate;
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow!\n");
        return;
    }
    printf("Removed plate: %d kg\n", stack[top--]);
}

void peek() {
    if (top == -1) printf("No plates loaded.\n");
    else printf("Top plate: %d kg\n", stack[top]);
}

void display() {
    int total = 20;
    printf("Barbell: 20 kg\nPlates (top to bottom):\n");
    for (int i = top; i >= 0; i--) {
        printf("%d kg\n", stack[i]);
        total += stack[i];
    }
    printf("Total weight: %d kg\n", total);
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Load Plate 2.Remove Plate 3.Peek 4.Display 5.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1: push(); break;
            case 2: pop(); break;
            case 3: peek(); break;
            case 4: display(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
