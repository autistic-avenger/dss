/* ============================================================
   EXPERIMENT 5: TRAIN COACH MANAGEMENT (SINGLY LINKED LIST)
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Coach {
    int coachNo;
    char type[30];
    struct Coach *next;
};

struct Coach *head5 = NULL;

void attachCoach(int no, char type[]) {
    struct Coach *p = malloc(sizeof(struct Coach));
    if (p == NULL) return;

    p->coachNo = no;
    strcpy(p->type, type);
    p->next = NULL;

    if (head5 == NULL) {
        head5 = p;
    } else {
        struct Coach *t = head5;
        while (t->next != NULL) t = t->next;
        t->next = p;
    }
    printf("Coach attached.\n");
}

void detachCoach(int no) {
    struct Coach *t = head5, *prev = NULL;

    while (t != NULL && t->coachNo != no) {
        prev = t;
        t = t->next;
    }

    if (t == NULL) {
        printf("Coach not found!\n");
        return;
    }

    if (prev == NULL) head5 = t->next;
    else prev->next = t->next;

    free(t);
    printf("Coach detached.\n");
}

void insertCoachAfter(int afterNo, int no, char type[]) {
    struct Coach *t = head5;

    while (t != NULL && t->coachNo != afterNo)
        t = t->next;

    if (t == NULL) {
        printf("Reference coach not found!\n");
        return;
    }

    struct Coach *p = malloc(sizeof(struct Coach));
    if (p == NULL) return;

    p->coachNo = no;
    strcpy(p->type, type);
    p->next = t->next;
    t->next = p;

    printf("Coach inserted.\n");
}

void displayCoaches() {
    struct Coach *t = head5;

    if (t == NULL) {
        printf("No coaches.\n");
        return;
    }

    while (t != NULL) {
        printf("Coach %d (%s) -> ", t->coachNo, t->type);
        t = t->next;
    }
    printf("NULL\n");
}

int main() {
    int ch, no, afterNo;
    char type[30];

    while (1) {
        printf("\n1.Attach 2.Detach 3.Insert After 4.Display 5.Exit\n");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter coach number and type: ");
                scanf("%d %29s", &no, type);
                attachCoach(no, type);
                break;
            case 2:
                printf("Enter coach number to detach: ");
                scanf("%d", &no);
                detachCoach(no);
                break;
            case 3:
                printf("Enter reference coach, new coach number and type: ");
                scanf("%d %d %29s", &afterNo, &no, type);
                insertCoachAfter(afterNo, no, type);
                break;
            case 4: displayCoaches(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
