#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int maximumCircularSum(int arr[], int n) {

    int totalSum = arr[0];

    int currentMax = arr[0];
    int maximumSum = arr[0];

    int currentMin = arr[0];
    int minimumSum = arr[0];

    for (int i = 1; i < n; i++) {

        // Maximum subarray
        currentMax =
            max(arr[i],
                currentMax + arr[i]);

        maximumSum =
            max(maximumSum, currentMax);

        // Minimum subarray
        currentMin =
            min(arr[i],
                currentMin + arr[i]);

        minimumSum =
            min(minimumSum, currentMin);

        totalSum += arr[i];
    }

    /*
     * If all numbers are negative,
     * totalSum - minimumSum would be 0,
     * representing an empty subarray,
     * which is not allowed.
     */
    if (maximumSum < 0) {
        return maximumSum;
    }

    int circularSum =
        totalSum - minimumSum;

    return max(maximumSum, circularSum);
}

int main() {

    int arr[] = {5, -3, 5};

    int n = sizeof(arr) / sizeof(arr[0]);

    int result =
        maximumCircularSum(arr, n);

    printf("Maximum circular subarray sum: %d\n",
           result);

    return 0;
}