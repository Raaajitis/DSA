#include <stdio.h>

#define V 4

int isSafeColor(int graph[V][V],
                int colors[],
                int vertex,
                int color) {

    for (int i = 0; i < V; i++) {

        if (graph[vertex][i] &&
            colors[i] == color) {

            return 0;
        }
    }

    return 1;
}

int colorGraph(int graph[V][V],
               int m,
               int colors[],
               int vertex) {

    // All vertices successfully colored
    if (vertex == V) {
        return 1;
    }

    // Try every available color
    for (int color = 1;
         color <= m;
         color++) {

        if (isSafeColor(
                graph,
                colors,
                vertex,
                color)) {

            // Choose
            colors[vertex] = color;

            // Explore
            if (colorGraph(
                    graph,
                    m,
                    colors,
                    vertex + 1)) {

                return 1;
            }

            // Backtrack
            colors[vertex] = 0;
        }
    }

    return 0;
}

int main() {

    int graph[V][V] = {

        {0, 1, 1, 1},
        {1, 0, 1, 0},
        {1, 1, 0, 1},
        {1, 0, 1, 0}

    };

    int m = 3;

    int colors[V] = {0};

    if (colorGraph(
            graph,
            m,
            colors,
            0)) {

        printf("Graph can be colored using %d colors.\n",
               m);

        printf("Color assignment:\n");

        for (int i = 0; i < V; i++) {

            printf("Vertex %d -> Color %d\n",
                   i,
                   colors[i]);
        }
    }

    else {

        printf("Graph cannot be colored using %d colors.\n",
               m);
    }

    return 0;
}