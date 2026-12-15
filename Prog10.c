/* ============================================================
   EXPERIMENT 10: LIBRARY CATALOG (HASH TABLE + CHAINING)
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 13

struct Book {
    int isbn;
    char title[50];
    char genre[30];
    struct Book *next;
};

struct Book *table[SIZE];
int collisionCount = 0;

void initialize() {
    for (int i = 0; i < SIZE; i++)
        table[i] = NULL;
}

int hashFunction(int isbn) {
    return isbn % SIZE;
}

void addBook() {
    int isbn;
    char title[50], genre[30];

    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    int index = hashFunction(isbn);
    struct Book *temp = table[index];

    while (temp != NULL) {
        if (temp->isbn == isbn) {
            printf("Book already exists!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Enter title: ");
    scanf(" %49[^\n]", title);
    printf("Enter genre: ");
    scanf(" %29[^\n]", genre);

    struct Book *newBook = malloc(sizeof(struct Book));
    if (newBook == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    if (table[index] != NULL) collisionCount++;

    newBook->isbn = isbn;
    strcpy(newBook->title, title);
    strcpy(newBook->genre, genre);

    newBook->next = table[index];
    table[index] = newBook;

    printf("Book added successfully!\n");
}

void getBook() {
    int isbn;
    printf("Enter ISBN to search: ");
    scanf("%d", &isbn);

    int index = hashFunction(isbn);
    struct Book *temp = table[index];

    while (temp != NULL) {
        if (temp->isbn == isbn) {
            printf("Book Found!\nISBN: %d\nTitle: %s\nGenre: %s\n",
                   temp->isbn, temp->title, temp->genre);
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

void display() {
    for (int i = 0; i < SIZE; i++) {
        struct Book *temp = table[i];
        printf("Bucket %d: ", i);

        while (temp != NULL) {
            printf("[%d, %s] -> ", temp->isbn, temp->title);
            temp = temp->next;
        }
        printf("NULL\n");
    }

    printf("Total Collisions: %d\n", collisionCount);
}

int main() {
    int choice;
    initialize();

    while (1) {
        printf("\n1.Add Book 2.Search Book 3.Display 4.Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: getBook(); break;
            case 3: display(); break;
            case 4: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
