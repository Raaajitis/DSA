#include <stdio.h>

#define ROWS 4
#define COLS 5

int dfs(int grid[ROWS][COLS],
        int row,
        int col) {

    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLS ||
        grid[row][col] == 0) {

        return 0;
    }

    // Mark visited
    grid[row][col] = 0;

    int size = 1;

    int rowDirection[8] = {
        -1, -1, -1,
         0,  0,
         1,  1,  1
    };

    int colDirection[8] = {
        -1, 0, 1,
        -1,    1,
        -1, 0, 1
    };

    for (int i = 0; i < 8; i++) {

        size += dfs(
            grid,
            row + rowDirection[i],
            col + colDirection[i]
        );
    }

    return size;
}

int largestRegion(int grid[ROWS][COLS]) {

    int maximum = 0;

    for (int i = 0; i < ROWS; i++) {

        for (int j = 0; j < COLS; j++) {

            if (grid[i][j] == 1) {

                int currentSize =
                    dfs(grid, i, j);

                if (currentSize > maximum) {
                    maximum = currentSize;
                }
            }
        }
    }

    return maximum;
}

int main() {

    int grid[ROWS][COLS] = {

        {1, 1, 0, 0, 0},
        {0, 1, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {0, 0, 1, 0, 0}

    };

    int result = largestRegion(grid);

    printf("Largest region size: %d\n",
           result);

    return 0;
}