#include <stdio.h>

#define MAX 100

int max(int a, int b) {
    return (a > b) ? a : b;
}

int minimumTaps(int n, int range[]) {

    int maxReach[MAX] = {0};

    // Convert taps into coverage information
    for (int i = 0; i <= n; i++) {

        int left = i - range[i];
        int right = i + range[i];

        if (left < 0)
            left = 0;

        if (right > n)
            right = n;

        maxReach[left] =
            max(maxReach[left], right);
    }

    int taps = 0;

    int currentEnd = 0;
    int farthest = 0;

    for (int i = 0; i < n; i++) {

        farthest =
            max(farthest, maxReach[i]);

        /*
         * We cannot move beyond i.
         * Therefore coverage is impossible.
         */
        if (farthest <= i) {
            return -1;
        }

        /*
         * Current selected coverage ends here.
         * Choose another tap.
         */
        if (i == currentEnd) {

            taps++;

            currentEnd = farthest;

            if (currentEnd >= n) {
                break;
            }
        }
    }

    return taps;
}

int main() {

    int n = 5;

    int range[] = {
        3, 4, 1, 1, 0, 0
    };

    int result =
        minimumTaps(n, range);

    if (result == -1) {

        printf("Garden cannot be fully watered.\n");

    } else {

        printf("Minimum taps required: %d\n",
               result);
    }

    return 0;
}