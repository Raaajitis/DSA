#include <stdio.h>

#define K 3
#define SIZE 3
#define MAX 100

struct HeapNode {

    int value;
    int arrayIndex;
    int elementIndex;
};

void swapNodes(struct HeapNode *a,
               struct HeapNode *b) {

    struct HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

void insertHeap(struct HeapNode heap[],
                int *heapSize,
                struct HeapNode node) {

    int index = *heapSize;

    heap[index] = node;
    (*heapSize)++;

    while (index > 0) {

        int parent = (index - 1) / 2;

        if (heap[parent].value <=
            heap[index].value) {

            break;
        }

        swapNodes(
            &heap[parent],
            &heap[index]
        );

        index = parent;
    }
}

struct HeapNode extractMin(
    struct HeapNode heap[],
    int *heapSize) {

    struct HeapNode minimum = heap[0];

    heap[0] = heap[*heapSize - 1];

    (*heapSize)--;

    int index = 0;

    while (1) {

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        int smallest = index;

        if (left < *heapSize &&
            heap[left].value <
            heap[smallest].value) {

            smallest = left;
        }

        if (right < *heapSize &&
            heap[right].value <
            heap[smallest].value) {

            smallest = right;
        }

        if (smallest == index) {
            break;
        }

        swapNodes(
            &heap[index],
            &heap[smallest]
        );

        index = smallest;
    }

    return minimum;
}

void mergeKArrays(int arrays[K][SIZE]) {

    struct HeapNode heap[MAX];

    int heapSize = 0;

    int result[K * SIZE];
    int resultIndex = 0;

    // Insert first element of each array
    for (int i = 0; i < K; i++) {

        struct HeapNode node;

        node.value = arrays[i][0];
        node.arrayIndex = i;
        node.elementIndex = 0;

        insertHeap(
            heap,
            &heapSize,
            node
        );
    }

    while (heapSize > 0) {

        struct HeapNode smallest =
            extractMin(heap, &heapSize);

        result[resultIndex++] =
            smallest.value;

        int nextIndex =
            smallest.elementIndex + 1;

        /*
         * Insert next element from the
         * same sorted array.
         */
        if (nextIndex < SIZE) {

            struct HeapNode nextNode;

            nextNode.value =
                arrays[smallest.arrayIndex]
                      [nextIndex];

            nextNode.arrayIndex =
                smallest.arrayIndex;

            nextNode.elementIndex =
                nextIndex;

            insertHeap(
                heap,
                &heapSize,
                nextNode
            );
        }
    }

    printf("Merged array:\n");

    for (int i = 0; i < resultIndex; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");
}

int main() {

    int arrays[K][SIZE] = {

        {1, 4, 7},
        {2, 5, 8},
        {3, 6, 9}

    };

    mergeKArrays(arrays);

    return 0;
}