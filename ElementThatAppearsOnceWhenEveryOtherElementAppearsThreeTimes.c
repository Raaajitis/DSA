#include <stdio.h>

int findUnique(int arr[], int n) {

    int ones = 0;
    int twos = 0;

    for (int i = 0; i < n; i++) {

        /*
         * Bits entering ones are those
         * seen once modulo 3.
         */
        ones =
            (ones ^ arr[i]) & ~twos;

        /*
         * Bits entering twos are those
         * seen twice modulo 3.
         */
        twos =
            (twos ^ arr[i]) & ~ones;
    }

    return ones;
}

int main() {

    int arr[] = {
        6, 1, 3, 3, 3, 6, 6
    };

    int n = sizeof(arr) / sizeof(arr[0]);

    int result = findUnique(arr, n);

    printf("Unique element: %d\n", result);

    return 0;
}