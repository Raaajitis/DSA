#include <stdio.h>
#include <limits.h>

#define MAX 100

int matrixChainMultiplication(int dimensions[],
                              int size) {

    /*
     * Number of matrices is one less
     * than number of dimensions.
     */
    int n = size - 1;

    long long dp[MAX][MAX] = {0};

    /*
     * length = number of matrices
     * currently being considered.
     */
    for (int length = 2;
         length <= n;
         length++) {

        for (int i = 1;
             i <= n - length + 1;
             i++) {

            int j = i + length - 1;

            dp[i][j] = LLONG_MAX;

            // Try every possible split
            for (int k = i; k < j; k++) {

                long long cost =
                    dp[i][k]
                    +
                    dp[k + 1][j]
                    +
                    (long long)dimensions[i - 1]
                    * dimensions[k]
                    * dimensions[j];

                if (cost < dp[i][j]) {

                    dp[i][j] = cost;
                }
            }
        }
    }

    return (int)dp[1][n];
}

int main() {

    int dimensions[] = {
        10, 30, 5, 60
    };

    int size =
        sizeof(dimensions) /
        sizeof(dimensions[0]);

    int result =
        matrixChainMultiplication(
            dimensions,
            size
        );

    printf("Minimum multiplication cost: %d\n",
           result);

    return 0;
}