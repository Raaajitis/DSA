#include <stdio.h>

#define V 6

void topologicalSort(int graph[V][V]) {

    int indegree[V] = {0};

    int queue[V];
    int front = 0;
    int rear = 0;

    int order[V];
    int count = 0;

    // Calculate indegrees
    for (int i = 0; i < V; i++) {

        for (int j = 0; j < V; j++) {

            if (graph[i][j]) {
                indegree[j]++;
            }
        }
    }

    // Insert tasks with no dependencies
    for (int i = 0; i < V; i++) {

        if (indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    while (front < rear) {

        int task = queue[front++];

        order[count++] = task;

        // Remove task from dependency graph
        for (int next = 0; next < V; next++) {

            if (graph[task][next]) {

                indegree[next]--;

                if (indegree[next] == 0) {
                    queue[rear++] = next;
                }
            }
        }
    }

    // Not every task could be processed
    if (count != V) {

        printf("No valid ordering exists.\n");
        printf("The graph contains a cycle.\n");

        return;
    }

    printf("Valid task order: ");

    for (int i = 0; i < V; i++) {
        printf("%d ", order[i]);
    }

    printf("\n");
}

int main() {

    int graph[V][V] = {0};

    graph[5][2] = 1;
    graph[5][0] = 1;

    graph[4][0] = 1;
    graph[4][1] = 1;

    graph[2][3] = 1;
    graph[3][1] = 1;

    topologicalSort(graph);

    return 0;
}