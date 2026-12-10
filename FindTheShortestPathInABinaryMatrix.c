#include <stdio.h>

#define N 3
#define MAX 100

struct Cell {
    int row;
    int col;
    int distance;
};

int shortestPath(int grid[N][N]) {

    // Start or destination blocked
    if (grid[0][0] == 1 ||
        grid[N - 1][N - 1] == 1) {

        return -1;
    }

    int visited[N][N] = {0};

    struct Cell queue[MAX];

    int front = 0;
    int rear = 0;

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

    queue[rear].row = 0;
    queue[rear].col = 0;
    queue[rear].distance = 1;

    rear++;

    visited[0][0] = 1;

    while (front < rear) {

        struct Cell current =
            queue[front++];

        // Destination reached
        if (current.row == N - 1 &&
            current.col == N - 1) {

            return current.distance;
        }

        for (int i = 0; i < 8; i++) {

            int newRow =
                current.row + rowDirection[i];

            int newCol =
                current.col + colDirection[i];

            if (newRow >= 0 &&
                newRow < N &&
                newCol >= 0 &&
                newCol < N &&
                grid[newRow][newCol] == 0 &&
                !visited[newRow][newCol]) {

                visited[newRow][newCol] = 1;

                queue[rear].row = newRow;
                queue[rear].col = newCol;

                queue[rear].distance =
                    current.distance + 1;

                rear++;
            }
        }
    }

    return -1;
}

int main() {

    int grid[N][N] = {
        {0, 1, 0},
        {0, 0, 0},
        {1, 0, 0}
    };

    int result = shortestPath(grid);

    if (result == -1) {

        printf("No path exists.\n");

    } else {

        printf("Shortest path length: %d\n",
               result);
    }

    return 0;
}