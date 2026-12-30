#include <stdio.h>

#define MAX 100

int maxCoins(int arr[], int n) {

    int values[MAX];

    // Add imaginary balloons
    values[0] = 1;

    for (int i = 0; i < n; i++) {
        values[i + 1] = arr[i];
    }

    values[n + 1] = 1;

    int size = n + 2;

    int dp[MAX][MAX] = {0};

    /*
     * gap is distance between
     * left and right boundaries.
     */
    for (int gap = 2;
         gap < size;
         gap++) {

        for (int left = 0;
             left + gap < size;
             left++) {

            int right = left + gap;

            for (int k = left + 1;
                 k < right;
                 k++) {

                int coins =
                    dp[left][k]
                    +
                    dp[k][right]
                    +
                    values[left]
                    * values[k]
                    * values[right];

                if (coins >
                    dp[left][right]) {

                    dp[left][right] = coins;
                }
            }
        }
    }

    return dp[0][size - 1];
}

int main() {

    int arr[] = {3, 1, 5, 8};

    int n = sizeof(arr) / sizeof(arr[0]);

    int result = maxCoins(arr, n);

    printf("Maximum coins: %d\n", result);

    return 0;
}