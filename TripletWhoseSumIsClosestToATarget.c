#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {

    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) return -1;
    if (x > y) return 1;

    return 0;
}

int threeSumClosest(int arr[], int n, int target) {

    if (n < 3) {
        return 0;
    }

    qsort(arr, n, sizeof(int), compare);

    int closestSum =
        arr[0] + arr[1] + arr[2];

    for (int i = 0; i < n - 2; i++) {

        int left = i + 1;
        int right = n - 1;

        while (left < right) {

            int currentSum =
                arr[i] +
                arr[left] +
                arr[right];

            if (abs(currentSum - target) <
                abs(closestSum - target)) {

                closestSum = currentSum;
            }

            if (currentSum < target) {

                left++;
            }

            else if (currentSum > target) {

                right--;
            }

            else {

                // Exact target found
                return target;
            }
        }
    }

    return closestSum;
}

int main() {

    int arr[] = {-1, 2, 1, -4};

    int n = sizeof(arr) / sizeof(arr[0]);

    int target = 1;

    int result =
        threeSumClosest(arr, n, target);

    printf("Closest triplet sum: %d\n",
           result);

    return 0;
}