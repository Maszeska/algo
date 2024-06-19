#include <iostream>

bool isCycleGraph(int** adjacencyMatrix, int n) {

    // Check if each vertex has degree 2
    for (int i = 0; i < n; ++i) {
        int degree = 0;
        for (int j = 0; j < n; ++j) {
            if (adjacencyMatrix[i][j] == 1) {
                degree++;
            }
        }
        if (degree != 2) {
            return false;
        }
    }

    // Check if the graph is connected
    bool* visited = new bool[n]();
    int* stack = new int[n]();
    int top = -1;
    stack[++top] = 0;


    while (top != -1) {
        int node = stack[top--];
        if (!visited[node]) {
            visited[node] = true;
            for (int i = 0; i < n; ++i) {
                if (adjacencyMatrix[node][i]) {
                    stack[++top] = i;
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            delete[] visited;
            delete[] stack;
            return false; // If any vertex is not visited, graph is disconnected
        }
    }

    delete[] visited;
    delete[] stack;
    return true;
}

int main() {
    int tests;
    std::cin >> tests;

    while (tests--) {
        int numVertices;
        std::cin >> numVertices; // Number of vertices
        int** adjacencyMatrix = new int*[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            adjacencyMatrix[i] = new int[numVertices];
            for (int j = 0; j < numVertices; ++j) {
                char c;
                std::cin >> c;
                adjacencyMatrix[i][j] = c - '0';
            }
        }

        std::cout << isCycleGraph(adjacencyMatrix, numVertices) << std::endl;

        // Deallocate memory
        for (int i = 0; i < numVertices; ++i) {
            delete[] adjacencyMatrix[i];
        }
        delete[] adjacencyMatrix;
    }
    return 0;
}
