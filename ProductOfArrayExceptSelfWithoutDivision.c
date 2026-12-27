#include <stdio.h>

void productExceptSelf(int arr[], int n) {

    long long result[n];

    long long prefix = 1;

    // Store product of elements to the left
    for (int i = 0; i < n; i++) {

        result[i] = prefix;

        prefix *= arr[i];
    }

    long long suffix = 1;

    // Multiply by product of elements to the right
    for (int i = n - 1; i >= 0; i--) {

        result[i] *= suffix;

        suffix *= arr[i];
    }

    printf("Result: ");

    for (int i = 0; i < n; i++) {
        printf("%lld ", result[i]);
    }

    printf("\n");
}

int main() {

    int arr[] = {1, 2, 3, 4};

    int n = sizeof(arr) / sizeof(arr[0]);

    productExceptSelf(arr, n);

    return 0;
}