#include <stdio.h>

#define V 7

int dfsSafe(int graph[V][V],
            int node,
            int state[]) {

    // Already known to be safe
    if (state[node] == 2) {
        return 1;
    }

    // Already known to be unsafe
    if (state[node] == 3) {
        return 0;
    }

    // Node appears again in current DFS path
    if (state[node] == 1) {
        return 0;
    }

    // Mark as currently exploring
    state[node] = 1;

    for (int neighbor = 0;
         neighbor < V;
         neighbor++) {

        if (graph[node][neighbor]) {

            if (!dfsSafe(graph,
                         neighbor,
                         state)) {

                state[node] = 3;

                return 0;
            }
        }
    }

    // Every outgoing path is safe
    state[node] = 2;

    return 1;
}

void findSafeNodes(int graph[V][V]) {

    int state[V] = {0};

    printf("Safe nodes: ");

    for (int i = 0; i < V; i++) {

        if (dfsSafe(graph, i, state)) {
            printf("%d ", i);
        }
    }

    printf("\n");
}

int main() {

    int graph[V][V] = {0};

    // 0 -> 1, 2
    graph[0][1] = 1;
    graph[0][2] = 1;

    // 1 -> 2, 3
    graph[1][2] = 1;
    graph[1][3] = 1;

    // 2 -> 5
    graph[2][5] = 1;

    // 3 -> 0
    graph[3][0] = 1;

    // 4 -> 5
    graph[4][5] = 1;

    // 6 -> 4, 5
    graph[6][4] = 1;
    graph[6][5] = 1;

    findSafeNodes(graph);

    return 0;
}