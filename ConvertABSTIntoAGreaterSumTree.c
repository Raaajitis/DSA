#include <stdio.h>
#include <stdlib.h>

struct Node {

    int data;

    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int value) {

    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

void convertToGreaterTree(struct Node *root,
                          int *runningSum) {

    if (root == NULL) {
        return;
    }

    // Visit greater values first
    convertToGreaterTree(
        root->right,
        runningSum
    );

    // Update current node
    *runningSum += root->data;

    root->data = *runningSum;

    // Then visit smaller values
    convertToGreaterTree(
        root->left,
        runningSum
    );
}

void inorder(struct Node *root) {

    if (root == NULL) {
        return;
    }

    inorder(root->left);

    printf("%d ", root->data);

    inorder(root->right);
}

int main() {

    struct Node *root = createNode(5);

    root->left = createNode(3);
    root->right = createNode(8);

    root->left->left = createNode(2);
    root->left->right = createNode(4);

    root->right->left = createNode(6);
    root->right->right = createNode(10);

    printf("Original inorder:\n");
    inorder(root);

    int runningSum = 0;

    convertToGreaterTree(
        root,
        &runningSum
    );

    printf("\n\nGreater Sum Tree inorder:\n");
    inorder(root);

    printf("\n");

    return 0;
}