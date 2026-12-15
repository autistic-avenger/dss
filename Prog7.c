/* ============================================================
   EXPERIMENT 7: EMPLOYEE DIRECTORY (BINARY SEARCH TREE)
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int empId;
    char name[50];
    struct Node *left, *right;
};

struct Node *root7 = NULL;

struct Node *createNode(int id, char name[]) {
    struct Node *p = malloc(sizeof(struct Node));
    if (p == NULL) exit(1);

    p->empId = id;
    strcpy(p->name, name);
    p->left = p->right = NULL;
    return p;
}

struct Node *insert(struct Node *root, int id, char name[]) {
    if (root == NULL) return createNode(id, name);

    if (id < root->empId)
        root->left = insert(root->left, id, name);
    else if (id > root->empId)
        root->right = insert(root->right, id, name);
    else
        printf("Duplicate Employee ID!\n");

    return root;
}

void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d - %s\n", root->empId, root->name);
        inorder(root->right);
    }
}

void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%d - %s\n", root->empId, root->name);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d - %s\n", root->empId, root->name);
    }
}

struct Node *search(struct Node *root, int id) {
    if (root == NULL || root->empId == id) return root;

    if (id < root->empId) return search(root->left, id);
    return search(root->right, id);
}

int main() {
    int ch, id;
    char name[50];

    while (1) {
        printf("\n1.Insert 2.Search 3.Inorder 4.Preorder 5.Postorder 6.Exit\n");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter Employee ID: ");
                scanf("%d", &id);
                printf("Enter Employee Name: ");
                scanf(" %49[^\n]", name);
                root7 = insert(root7, id, name);
                break;
            case 2: {
                printf("Enter ID to search: ");
                scanf("%d", &id);
                struct Node *p = search(root7, id);
                if (p) printf("Found: %d - %s\n", p->empId, p->name);
                else printf("Employee not found!\n");
                break;
            }
            case 3: inorder(root7); break;
            case 4: preorder(root7); break;
            case 5: postorder(root7); break;
            case 6: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
