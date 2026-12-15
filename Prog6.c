/* ============================================================
   EXPERIMENT 6: MUSIC PLAYLIST (DOUBLY CIRCULAR LINKED LIST)
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Song {
    char name[50];
    struct Song *next;
    struct Song *prev;
};

struct Song *head6 = NULL, *current6 = NULL;

struct Song *createSong(char name[]) {
    struct Song *p = malloc(sizeof(struct Song));
    if (p == NULL) return NULL;

    strcpy(p->name, name);
    p->next = p->prev = NULL;
    return p;
}

void addSong() {
    char name[50];
    printf("Enter song name: ");
    scanf(" %49[^\n]", name);

    struct Song *p = createSong(name);
    if (p == NULL) return;

    if (head6 == NULL) {
        head6 = current6 = p;
        p->next = p->prev = p;
    } else {
        struct Song *tail = head6->prev;
        p->next = head6;
        p->prev = tail;
        tail->next = p;
        head6->prev = p;
    }
    printf("Song added.\n");
}

void removeSong() {
    if (head6 == NULL) {
        printf("Playlist empty!\n");
        return;
    }

    char name[50];
    printf("Enter song name to remove: ");
    scanf(" %49[^\n]", name);

    struct Song *p = head6;
    do {
        if (strcmp(p->name, name) == 0) {
            if (p->next == p) {
                head6 = current6 = NULL;
            } else {
                p->prev->next = p->next;
                p->next->prev = p->prev;

                if (p == head6) head6 = p->next;
                if (p == current6) current6 = p->next;
            }
            free(p);
            printf("Song removed.\n");
            return;
        }
        p = p->next;
    } while (p != head6);

    printf("Song not found!\n");
}

void nextSong() {
    if (current6 == NULL) printf("Playlist empty!\n");
    else {
        current6 = current6->next;
        printf("Playing: %s\n", current6->name);
    }
}

void previousSong() {
    if (current6 == NULL) printf("Playlist empty!\n");
    else {
        current6 = current6->prev;
        printf("Playing: %s\n", current6->name);
    }
}

void searchSong() {
    if (head6 == NULL) {
        printf("Playlist empty!\n");
        return;
    }

    char name[50];
    printf("Enter song to search: ");
    scanf(" %49[^\n]", name);

    struct Song *p = head6;
    do {
        if (strcmp(p->name, name) == 0) {
            current6 = p;
            printf("Playing: %s\n", current6->name);
            return;
        }
        p = p->next;
    } while (p != head6);

    printf("Song not found!\n");
}

void displayPlaylist() {
    if (head6 == NULL) {
        printf("Playlist empty!\n");
        return;
    }

    struct Song *p = head6;
    do {
        if (p == current6) printf("[Playing] ");
        printf("%s\n", p->name);
        p = p->next;
    } while (p != head6);
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Add Song 2.Remove Song 3.Next 4.Previous 5.Search/Play 6.Display 7.Exit\n");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addSong(); break;
            case 2: removeSong(); break;
            case 3: nextSong(); break;
            case 4: previousSong(); break;
            case 5: searchSong(); break;
            case 6: displayPlaylist(); break;
            case 7: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
