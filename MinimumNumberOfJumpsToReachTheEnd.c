#include <stdio.h>

int minimumJumps(int arr[], int n) {

    if (n <= 1) {
        return 0;
    }

    if (arr[0] == 0) {
        return -1;
    }

    int jumps = 0;
    int currentEnd = 0;
    int farthest = 0;

    for (int i = 0; i < n - 1; i++) {

        int reach = i + arr[i];

        if (reach > farthest) {
            farthest = reach;
        }

        /*
         * Reached the end of the range
         * covered by current number of jumps.
         */
        if (i == currentEnd) {

            // Cannot move any farther
            if (farthest <= i) {
                return -1;
            }

            jumps++;
            currentEnd = farthest;

            if (currentEnd >= n - 1) {
                return jumps;
            }
        }
    }

    return -1;
}

int main() {

    int arr[] = {2, 3, 1, 1, 4};

    int n = sizeof(arr) / sizeof(arr[0]);

    int result = minimumJumps(arr, n);

    if (result == -1) {

        printf("Last index cannot be reached.\n");

    } else {

        printf("Minimum jumps required: %d\n",
               result);
    }

    return 0;
}