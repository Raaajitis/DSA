#include <stdio.h>

#define MAX 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* ---------- MAX HEAP ---------- */

void insertMax(int heap[], int *size, int value) {

    int i = (*size)++;
    heap[i] = value;

    while (i > 0) {

        int parent = (i - 1) / 2;

        if (heap[parent] >= heap[i])
            break;

        swap(&heap[parent], &heap[i]);
        i = parent;
    }
}

int extractMax(int heap[], int *size) {

    int result = heap[0];

    heap[0] = heap[--(*size)];

    int i = 0;

    while (1) {

        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < *size &&
            heap[left] > heap[largest])
            largest = left;

        if (right < *size &&
            heap[right] > heap[largest])
            largest = right;

        if (largest == i)
            break;

        swap(&heap[i], &heap[largest]);
        i = largest;
    }

    return result;
}

/* ---------- MIN HEAP ---------- */

void insertMin(int heap[], int *size, int value) {

    int i = (*size)++;
    heap[i] = value;

    while (i > 0) {

        int parent = (i - 1) / 2;

        if (heap[parent] <= heap[i])
            break;

        swap(&heap[parent], &heap[i]);
        i = parent;
    }
}

int extractMin(int heap[], int *size) {

    int result = heap[0];

    heap[0] = heap[--(*size)];

    int i = 0;

    while (1) {

        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < *size &&
            heap[left] < heap[smallest])
            smallest = left;

        if (right < *size &&
            heap[right] < heap[smallest])
            smallest = right;

        if (smallest == i)
            break;

        swap(&heap[i], &heap[smallest]);
        i = smallest;
    }

    return result;
}

void runningMedian(int stream[], int n) {

    int maxHeap[MAX];
    int minHeap[MAX];

    int maxSize = 0;
    int minSize = 0;

    for (int i = 0; i < n; i++) {

        int value = stream[i];

        if (maxSize == 0 ||
            value <= maxHeap[0]) {

            insertMax(maxHeap, &maxSize, value);

        } else {

            insertMin(minHeap, &minSize, value);
        }

        /* Balance the heaps */

        if (maxSize > minSize + 1) {

            int moved =
                extractMax(maxHeap, &maxSize);

            insertMin(minHeap, &minSize, moved);
        }

        else if (minSize > maxSize + 1) {

            int moved =
                extractMin(minHeap, &minSize);

            insertMax(maxHeap, &maxSize, moved);
        }

        double median;

        if (maxSize == minSize) {

            median =
                (maxHeap[0] + minHeap[0]) / 2.0;
        }

        else if (maxSize > minSize) {

            median = maxHeap[0];
        }

        else {

            median = minHeap[0];
        }

        printf("After inserting %d -> Median = %.1f\n",
               value, median);
    }
}

int main() {

    int stream[] = {5, 15, 1, 3};

    int n =
        sizeof(stream) / sizeof(stream[0]);

    runningMedian(stream, n);

    return 0;
}