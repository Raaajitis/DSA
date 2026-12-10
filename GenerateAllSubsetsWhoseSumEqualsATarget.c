#include <stdio.h>

#define MAX 100

void findSubsets(int arr[],
                 int n,
                 int index,
                 int target,
                 int currentSum,
                 int subset[],
                 int subsetSize,
                 int *found) {

    // Target reached
    if (currentSum == target) {

        for (int i = 0; i < subsetSize; i++) {
            printf("%d ", subset[i]);
        }

        printf("\n");

        *found = 1;
        return;
    }

    // No more elements or sum too large
    if (index == n || currentSum > target) {
        return;
    }

    // Choice 1: Include current element
    subset[subsetSize] = arr[index];

    findSubsets(
        arr,
        n,
        index + 1,
        target,
        currentSum + arr[index],
        subset,
        subsetSize + 1,
        found
    );

    // Choice 2: Exclude current element
    findSubsets(
        arr,
        n,
        index + 1,
        target,
        currentSum,
        subset,
        subsetSize,
        found
    );
}

int main() {

    int arr[] = {2, 3, 5, 6, 8, 10};

    int n = sizeof(arr) / sizeof(arr[0]);

    int target = 10;

    int subset[MAX];

    int found = 0;

    printf("Subsets with sum %d:\n", target);

    findSubsets(
        arr,
        n,
        0,
        target,
        0,
        subset,
        0,
        &found
    );

    if (!found) {
        printf("No subset found.\n");
    }

    return 0;
}