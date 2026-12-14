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

int searchInorder(int inorder[],
                  int start,
                  int end,
                  int value) {

    for (int i = start; i <= end; i++) {

        if (inorder[i] == value) {
            return i;
        }
    }

    return -1;
}

struct Node* buildTree(int preorder[],
                       int inorder[],
                       int start,
                       int end,
                       int *preIndex) {

    if (start > end) {
        return NULL;
    }

    // Next preorder element is root
    int rootValue =
        preorder[*preIndex];

    (*preIndex)++;

    struct Node *root =
        createNode(rootValue);

    // Single node
    if (start == end) {
        return root;
    }

    // Find root in inorder traversal
    int inorderIndex =
        searchInorder(
            inorder,
            start,
            end,
            rootValue
        );

    // Construct left subtree
    root->left =
        buildTree(
            preorder,
            inorder,
            start,
            inorderIndex - 1,
            preIndex
        );

    // Construct right subtree
    root->right =
        buildTree(
            preorder,
            inorder,
            inorderIndex + 1,
            end,
            preIndex
        );

    return root;
}

void postorder(struct Node *root) {

    if (root == NULL) {
        return;
    }

    postorder(root->left);
    postorder(root->right);

    printf("%d ", root->data);
}

int main() {

    int preorder[] = {
        3, 9, 20, 15, 7
    };

    int inorder[] = {
        9, 3, 15, 20, 7
    };

    int n =
        sizeof(preorder) /
        sizeof(preorder[0]);

    int preIndex = 0;

    struct Node *root =
        buildTree(
            preorder,
            inorder,
            0,
            n - 1,
            &preIndex
        );

    printf("Postorder of reconstructed tree:\n");

    postorder(root);

    printf("\n");

    return 0;
}