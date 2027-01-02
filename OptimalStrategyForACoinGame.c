#include <stdio.h>

#define MAX 100

int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int optimalCoinGame(int coins[], int n) {

    int dp[MAX][MAX] = {0};

    // One coin
    for (int i = 0; i < n; i++) {
        dp[i][i] = coins[i];
    }

    // Two coins
    for (int i = 0; i < n - 1; i++) {

        dp[i][i + 1] =
            max(coins[i], coins[i + 1]);
    }

    /*
     * Solve larger intervals.
     */
    for (int length = 3;
         length <= n;
         length++) {

        for (int i = 0;
             i <= n - length;
             i++) {

            int j = i + length - 1;

            int x =
                (i + 2 <= j)
                ? dp[i + 2][j]
                : 0;

            int y =
                (i + 1 <= j - 1)
                ? dp[i + 1][j - 1]
                : 0;

            int z =
                (i <= j - 2)
                ? dp[i][j - 2]
                : 0;

            int takeLeft =
                coins[i] + min(x, y);

            int takeRight =
                coins[j] + min(y, z);

            dp[i][j] =
                max(takeLeft, takeRight);
        }
    }

    return dp[0][n - 1];
}

int main() {

    int coins[] = {8, 15, 3, 7};

    int n = sizeof(coins) / sizeof(coins[0]);

    int result =
        optimalCoinGame(coins, n);

    printf("Maximum guaranteed amount: %d\n",
           result);

    return 0;
}