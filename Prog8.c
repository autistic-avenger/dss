/* ============================================================
   EXPERIMENT 8: HOSPITAL EMERGENCY TRIAGE (MAX HEAP)
   ============================================================ */
#include <stdio.h>
#include <string.h>

#define MAX 20

struct Patient {
    char name[50];
    int severity;
};

struct Patient heap[MAX];
int heapSize = 0;

void swap(struct Patient *a, struct Patient *b) {
    struct Patient temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(int i) {
    if (i == 0) return;

    int parent = (i - 1) / 2;
    if (heap[i].severity > heap[parent].severity) {
        swap(&heap[i], &heap[parent]);
        heapifyUp(parent);
    }
}

void heapifyDown(int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heapSize &&
        heap[left].severity > heap[largest].severity)
        largest = left;

    if (right < heapSize &&
        heap[right].severity > heap[largest].severity)
        largest = right;

    if (largest != i) {
        swap(&heap[i], &heap[largest]);
        heapifyDown(largest);
    }
}

void admitPatient() {
    if (heapSize == MAX) {
        printf("Hospital queue is full!\n");
        return;
    }

    struct Patient p;
    printf("Enter patient name: ");
    scanf(" %49[^\n]", p.name);
    printf("Enter severity (1-10): ");
    scanf("%d", &p.severity);

    if (p.severity < 1 || p.severity > 10) {
        printf("Invalid severity!\n");
        return;
    }

    heap[heapSize] = p;
    heapifyUp(heapSize);
    heapSize++;
    printf("Patient admitted!\n");
}

void treatPatient() {
    if (heapSize == 0) {
        printf("No patients waiting!\n");
        return;
    }

    printf("Treating: %s (Severity %d)\n",
           heap[0].name, heap[0].severity);

    heap[0] = heap[heapSize - 1];
    heapSize--;

    if (heapSize > 0) heapifyDown(0);
}

void displayPatients() {
    if (heapSize == 0) {
        printf("No patients waiting!\n");
        return;
    }

    for (int i = 0; i < heapSize; i++)
        printf("%s - Severity %d\n", heap[i].name, heap[i].severity);
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Admit Patient 2.Treat Patient 3.Display 4.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1: admitPatient(); break;
            case 2: treatPatient(); break;
            case 3: displayPatients(); break;
            case 4: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
