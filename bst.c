#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 100

// Structure for each node (record) in the database
typedef struct Node {
    int id;
    char name[NAME_LEN];
    struct Node* left;
    struct Node* right;
} Node;

// Function to create a new node
Node* createNode(int id, const char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    newNode->id = id;
    strncpy(newNode->name, name, NAME_LEN - 1);
    newNode->name[NAME_LEN - 1] = '\0';
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert a new record into the binary tree
Node* insertNode(Node* root, int id, const char* name) {
    if (root == NULL) {
        return createNode(id, name);
    }

    if (id < root->id)
        root->left = insertNode(root->left, id, name);
    else if (id > root->id)
        root->right = insertNode(root->right, id, name);
    else
        printf("Duplicate ID %d not inserted.\n", id);

    return root;
}

// In-order traversal to display the database (sorted by ID)
void inOrder(Node* root) {
    if (root) {
        inOrder(root->left);
        printf("ID: %d, Name: %s\n", root->id, root->name);
        inOrder(root->right);
    }
}

// Free all nodes in the tree
void freeTree(Node* root) {
    if (root) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Main function to interact with the database
int main() {
    Node* root = NULL;
    int choice, id;
    char name[NAME_LEN];

    do {
        printf("\n--- Database Menu ---\n");
        printf("1. Insert Record\n");
        printf("2. Display Records (In-Order)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter ID: ");
                scanf("%d", &id);
                getchar(); // consume newline
                printf("Enter Name: ");
                fgets(name, NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0'; // remove newline
                root = insertNode(root, id, name);
                break;

            case 2:
                printf("\n--- Database Records (Sorted by ID) ---\n");
                inOrder(root);
                break;

            case 0:
                freeTree(root);
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    return 0;
}






