#include <stdio.h>

void nextGreaterCircular(int arr[], int n) {

    int stack[n];
    int result[n];

    int top = -1;

    // Simulate traversing the array twice
    for (int i = 2 * n - 1; i >= 0; i--) {

        int index = i % n;

        // Remove elements that cannot be answers
        while (top >= 0 &&
               stack[top] <= arr[index]) {

            top--;
        }

        /*
         * Only store answers during the
         * actual first copy of the array.
         */
        if (i < n) {

            if (top == -1) {
                result[index] = -1;
            }
            else {
                result[index] = stack[top];
            }
        }

        stack[++top] = arr[index];
    }

    printf("Next greater elements:\n");

    for (int i = 0; i < n; i++) {

        printf("%d -> %d\n",
               arr[i],
               result[i]);
    }
}

int main() {

    int arr[] = {5, 4, 3, 2, 1};

    int n = sizeof(arr) / sizeof(arr[0]);

    nextGreaterCircular(arr, n);

    return 0;
}
