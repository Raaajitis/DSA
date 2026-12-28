#include <stdio.h>

#define N 4

int min(int a, int b) {
    return (a < b) ? a : b;
}

int minimumTrianglePath(int triangle[N][N]) {

    /*
     * dp initially stores the final row.
     */
    int dp[N];

    for (int i = 0; i < N; i++) {
        dp[i] = triangle[N - 1][i];
    }

    /*
     * Move upward from the
     * second-last row.
     */
    for (int row = N - 2;
         row >= 0;
         row--) {

        for (int col = 0;
             col <= row;
             col++) {

            dp[col] =
                triangle[row][col]
                +
                min(
                    dp[col],
                    dp[col + 1]
                );
        }
    }

    return dp[0];
}

int main() {

    int triangle[N][N] = {

        {2, 0, 0, 0},
        {3, 4, 0, 0},
        {6, 5, 7, 0},
        {4, 1, 8, 3}

    };

    int result =
        minimumTrianglePath(triangle);

    printf("Minimum path sum: %d\n",
           result);

    return 0;
}