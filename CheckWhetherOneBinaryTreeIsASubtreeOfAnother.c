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

int areIdentical(struct Node *root1,
                 struct Node *root2) {

    // Both trees ended together
    if (root1 == NULL &&
        root2 == NULL) {

        return 1;
    }

    // Only one tree ended
    if (root1 == NULL ||
        root2 == NULL) {

        return 0;
    }

    // Values must match
    if (root1->data != root2->data) {
        return 0;
    }

    return
        areIdentical(
            root1->left,
            root2->left
        )
        &&
        areIdentical(
            root1->right,
            root2->right
        );
}

int isSubtree(struct Node *mainTree,
              struct Node *subTree) {

    // Empty tree is considered a subtree
    if (subTree == NULL) {
        return 1;
    }

    if (mainTree == NULL) {
        return 0;
    }

    // Try matching from current node
    if (areIdentical(mainTree, subTree)) {
        return 1;
    }

    // Search left and right subtrees
    return
        isSubtree(
            mainTree->left,
            subTree
        )
        ||
        isSubtree(
            mainTree->right,
            subTree
        );
}

int main() {

    /*
             Main Tree

                10
               /  \
              4    6
             / \
            1   2
               /
              8
    */

    struct Node *mainTree = createNode(10);

    mainTree->left = createNode(4);
    mainTree->right = createNode(6);

    mainTree->left->left = createNode(1);
    mainTree->left->right = createNode(2);

    mainTree->left->right->left =
        createNode(8);

    /*
             Subtree

               4
              / \
             1   2
                /
               8
    */

    struct Node *subTree = createNode(4);

    subTree->left = createNode(1);
    subTree->right = createNode(2);

    subTree->right->left =
        createNode(8);

    if (isSubtree(mainTree, subTree)) {

        printf("The second tree is a subtree.\n");

    } else {

        printf("The second tree is not a subtree.\n");
    }

    return 0;
}