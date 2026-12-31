#include <stdio.h>

#define MAX 100

void slidingWindowMaximum(int arr[], int n, int k) {

    if (k <= 0 || k > n) {
        printf("Invalid window size.\n");
        return;
    }

    int deque[MAX];

    int front = 0;
    int rear = -1;

    printf("Window maximums: ");

    for (int i = 0; i < n; i++) {

        /*
         * Remove indices outside
         * the current window.
         */
        while (front <= rear &&
               deque[front] <= i - k) {

            front++;
        }

        /*
         * Remove smaller elements.
         * They can never become maximum
         * while current element exists.
         */
        while (front <= rear &&
               arr[deque[rear]] <= arr[i]) {

            rear--;
        }

        deque[++rear] = i;

        /*
         * First complete window ends
         * at index k - 1.
         */
        if (i >= k - 1) {

            printf("%d ",
                   arr[deque[front]]);
        }
    }

    printf("\n");
}

int main() {

    int arr[] = {
        1, 3, -1, -3, 5, 3, 6, 7
    };

    int n = sizeof(arr) / sizeof(arr[0]);

    int k = 3;

    slidingWindowMaximum(arr, n, k);

    return 0;
}