#include <stdio.h>
#include <string.h>

#define STATES 10000

int toNumber(char str[]) {

    int value = 0;

    for (int i = 0; i < 4; i++) {
        value = value * 10 + (str[i] - '0');
    }

    return value;
}

int changeDigit(int number,
                int position,
                int direction) {

    int powers[] = {1000, 100, 10, 1};

    int power = powers[position];

    int digit = (number / power) % 10;

    int newDigit =
        (digit + direction + 10) % 10;

    return number +
           (newDigit - digit) * power;
}

int minimumLockMoves(char target[],
                     char deadEnds[][5],
                     int deadCount) {

    int blocked[STATES] = {0};
    int visited[STATES] = {0};

    for (int i = 0; i < deadCount; i++) {

        blocked[toNumber(deadEnds[i])] = 1;
    }

    int targetNumber = toNumber(target);

    if (blocked[0]) {
        return -1;
    }

    int queue[STATES];
    int distance[STATES];

    int front = 0;
    int rear = 0;

    queue[rear] = 0;
    distance[rear] = 0;

    rear++;

    visited[0] = 1;

    while (front < rear) {

        int current = queue[front];
        int moves = distance[front];

        front++;

        if (current == targetNumber) {
            return moves;
        }

        for (int position = 0;
             position < 4;
             position++) {

            // Rotate forward
            int next =
                changeDigit(
                    current,
                    position,
                    1
                );

            if (!blocked[next] &&
                !visited[next]) {

                visited[next] = 1;

                queue[rear] = next;
                distance[rear] = moves + 1;

                rear++;
            }

            // Rotate backward
            next =
                changeDigit(
                    current,
                    position,
                    -1
                );

            if (!blocked[next] &&
                !visited[next]) {

                visited[next] = 1;

                queue[rear] = next;
                distance[rear] = moves + 1;

                rear++;
            }
        }
    }

    return -1;
}

int main() {

    char deadEnds[][5] = {
        "0201",
        "0101",
        "0102",
        "1212",
        "2002"
    };

    int deadCount =
        sizeof(deadEnds) / sizeof(deadEnds[0]);

    char target[] = "0202";

    int result =
        minimumLockMoves(
            target,
            deadEnds,
            deadCount
        );

    if (result == -1) {

        printf("Target cannot be reached.\n");

    } else {

        printf("Minimum moves: %d\n", result);
    }

    return 0;
}