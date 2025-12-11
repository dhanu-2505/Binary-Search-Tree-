#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a tree node
typedef struct Node {
    int key;                // Unique key for the record
    char data[100];        // Data associated with the key
    struct Node* left;     // Pointer to the left child
    struct Node* right;    // Pointer to the right child
} Node;

// Function to create a new node
Node* create_node(int key, const char* data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->key = key;
    strcpy(new_node->data, data);
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Function to insert a new record into the binary tree
Node* insert(Node* root, int key, const char* data) {
    if (root == NULL) {
        return create_node(key, data);
    }
    if (key < root->key) {
        root->left = insert(root->left, key, data);
    } else if (key > root->key) {
        root->right = insert(root->right, key, data);
    }
    return root;
}

// Function to search for a record by key
Node* search(Node* root, int key) {
    if (root == NULL || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Function to display the tree in-order (sorted order)
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("Key: %d, Data: %s\n", root->key, root->data);
        inorder(root->right);
    }
}

// Main function to demonstrate the binary tree
int main() {
    Node* root = NULL;

    // Inserting records into the binary tree
    root = insert(root, 5, "Record 5");
    root = insert(root, 3, "Record 3");
    root = insert(root, 7, "Record 7");
    root = insert(root, 2, "Record 2");
    root = insert(root, 4, "Record 4");
    root = insert(root, 6, "Record 6");
    root = insert(root, 8, "Record 8");

    // Displaying the records in sorted order
    printf("In-order traversal of the binary tree:\n");
    inorder(root);

    // Searching for a record
    int search_key = 4;
    Node* result = search(root, search_key);
    if (result != NULL) {
        printf("Found: Key: %d, Data: %s\n", result->key, result->data);
    } else {
        printf("Record with key %d not found.\n", search_key);
    }

    // Freeing memory (not implemented in this example)
    // You should implement a function to free the tree nodes to avoid memory leaks.

    return 0;
}
