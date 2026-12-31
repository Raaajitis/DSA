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

struct Node* findLCA(struct Node *root,
                     int p,
                     int q) {

    if (root == NULL) {
        return NULL;
    }

    /*
     * Current node itself is one
     * of the target nodes.
     */
    if (root->data == p ||
        root->data == q) {

        return root;
    }

    struct Node *leftResult =
        findLCA(
            root->left,
            p,
            q
        );

    struct Node *rightResult =
        findLCA(
            root->right,
            p,
            q
        );

    /*
     * Targets were found on
     * different sides.
     */
    if (leftResult != NULL &&
        rightResult != NULL) {

        return root;
    }

    /*
     * Return whichever side
     * contains a target.
     */
    if (leftResult != NULL) {
        return leftResult;
    }

    return rightResult;
}

int main() {

    struct Node *root = createNode(3);

    root->left = createNode(5);
    root->right = createNode(1);

    root->left->left = createNode(6);
    root->left->right = createNode(2);

    root->right->left = createNode(0);
    root->right->right = createNode(8);

    root->left->right->left =
        createNode(7);

    root->left->right->right =
        createNode(4);

    int p = 7;
    int q = 4;

    struct Node *lca =
        findLCA(root, p, q);

    if (lca != NULL) {

        printf("Lowest Common Ancestor: %d\n",
               lca->data);

    } else {

        printf("LCA not found.\n");
    }

    return 0;
}