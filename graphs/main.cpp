#include <iostream>

struct Vertex {
    int numNeighbors;
    int* neighbors;
    bool visited;   // For counting components
};

struct Graph {
    int numVertices;
    Vertex* vertices;

    Graph() : numVertices(0), vertices(nullptr) {}

    ~Graph() {
        if (vertices != nullptr) {
            for (int i = 0; i < numVertices; i++) {
                delete[] vertices[i].neighbors;
            }
            delete[] vertices;
        }
    }
};

void readGraph(Graph &graph);
void swap(int& a, int& b);
int medianOfThree(const int* array, const int* degrees, int low, int high);
int partition(int* array, const int* degrees, int low, int high);
void quickSort(int* array, const int* degrees, int low, int high);
void printDegreeSequence(int numVertices, int* degrees, const int* ordering);
void DFS(const Graph &graph, int vertex);
int countComponents(const Graph &graph);
bool isBipartite(const Graph &graph);
void markUnavailableColors(const Graph &graph, int vertex, const int* colors, bool* available);
int findSmallestAvailableColor(int numVertices, const bool* available);
void resetAvailability(const Graph &graph, int vertex, const int* colors, bool* available);
void largestFirstOrdering(const Graph &graph, int* ordering);
void color(const Graph &graph, const int* ordering);
void printComplementEdges(const Graph &graph);
void printQuestionmark();
void printOutput(const Graph &graph);


int main() {
    int numGraphs;
    scanf("%d", &numGraphs);

    for (int g = 0; g < numGraphs; g++) {
        Graph graph;
        readGraph(graph);
        printOutput(graph);
    }
    return 0;
}

void readGraph(Graph &graph) {
    scanf("%d", &graph.numVertices);
    graph.vertices = new Vertex[graph.numVertices];

    for (int i = 0; i < graph.numVertices; i++) {
        scanf("%d", &graph.vertices[i].numNeighbors);
        graph.vertices[i].visited = false;

        graph.vertices[i].neighbors = new int[graph.vertices[i].numNeighbors];
        for (int j = 0; j < graph.vertices[i].numNeighbors; j++) {
            scanf("%d", &graph.vertices[i].neighbors[j]);
            graph.vertices[i].neighbors[j]--; // Adjust neighbor index to be 0-based
        }
    }
}

void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int medianOfThree(const int* array, const int* degrees, int low, int high) {
    int mid = low + (high - low) / 2;
    int a = degrees[array[low]];
    int b = degrees[array[mid]];
    int c = degrees[array[high]];
    if ((a <= b && b <= c) || (c <= b && b <= a))
        return mid;
    else if ((b <= a && a <= c) || (c <= a && a <= b))
        return low;
    else
        return high;
}

int partition(int* array, const int* degrees, int low, int high) {
    int pivotIndex = medianOfThree(array, degrees, low, high);
    int pivot = degrees[array[pivotIndex]];
    swap(array[pivotIndex], array[high]);    // Swap pivot element with the last element
    int i = low - 1; // Index of smaller element

    for (int j = low; j < high; ++j) {
        if (degrees[array[j]] > pivot || (degrees[array[j]] == pivot && array[j] < array[high])) {
            ++i;
            swap(array[i], array[j]);
        }
    }
    swap(array[i + 1], array[high]);
    return i + 1;
}

void quickSort(int* array, const int* degrees, int low, int high) {
    if (low < high) {
        int pi = partition(array, degrees, low, high);
        quickSort(array, degrees, low, pi - 1);  // Sort left side
        quickSort(array, degrees, pi + 1, high); // Sort right side
    }
}

void largestFirstOrdering(const Graph &graph, int* ordering) {
    int* degrees = new int[graph.numVertices];
    for (int i = 0; i < graph.numVertices; ++i) {
        degrees[i] = graph.vertices[i].numNeighbors;
    }

    for (int i = 0; i < graph.numVertices; ++i) {
        ordering[i] = i;
    }

    // Sort the vertices using quickSort based on their degrees (descending order)
    quickSort(ordering, degrees, 0, graph.numVertices - 1);

    printDegreeSequence(graph.numVertices, degrees, ordering);

    delete[] degrees;
}

void printDegreeSequence(int numVertices, int* degrees, const int* ordering) {
    for (int i = 0; i < numVertices; ++i) {
        printf("%d", degrees[ordering[i]]);
        if (i < numVertices - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

void DFS(const Graph &graph, int vertex) {
    graph.vertices[vertex].visited = true; // Mark the current vertex as visited

    for (int i = 0; i < graph.vertices[vertex].numNeighbors; i++) {
        int neighbor = graph.vertices[vertex].neighbors[i];
        if (!graph.vertices[neighbor].visited) { // If the neighbor has not been visited go again
            DFS(graph, neighbor);
        }
    }
}

int countComponents(const Graph &graph) {
    int count = 0;
    for (int i = 0; i < graph.numVertices; i++) {
        if (!graph.vertices[i].visited) { // If a vertex has not been visited, start DFS from it
            DFS(graph, i);
            count++;
        }
    }
    return count;
}

bool isBipartite(const Graph &graph) {
    if (graph.numVertices == 0) {
        return true;
    }

    int* color = new int[graph.numVertices];
    for (int i = 0; i < graph.numVertices; i++) {
        color[i] = -1;
    }

    int* queue = new int[graph.numVertices];
    int index = 0;

    // Use BFS to check bipartiteness
    for (int i = 0; i < graph.numVertices; i++) {
        if (color[i] == -1) {
            queue[index++] = i;
            color[i] = 0;

            while (index > 0) {
                int u = queue[--index];
                for (int j = 0; j < graph.vertices[u].numNeighbors; j++) {
                    int k = graph.vertices[u].neighbors[j];
                    if (color[k] == -1) { // If the neighbor is uncolored, assign alternate color
                        color[k] = 1 - color[u];
                        queue[index++] = k;
                    } else if (color[k] == color[u]) { // If the neighbor has the same color, the graph is not bipartite
                        delete[] color;
                        delete[] queue;
                        return false;
                    }
                }
            }
        }
    }
    delete[] color;
    delete[] queue;
    return true;
}

void markUnavailableColors(const Graph &graph, int vertex, const int* colors, bool* available) {
    for (int j = 0; j < graph.vertices[vertex].numNeighbors; j++) {
        int neighbor = graph.vertices[vertex].neighbors[j];
        if (colors[neighbor] != 0) {
            available[colors[neighbor]] = false;
        }
    }
}

int findSmallestAvailableColor(int numVertices, const bool* available) {
    int color;
    for (color = 1; color <= numVertices; color++) {
        if (available[color]) {
            break;
        }
    }
    return color;
}

void resetAvailability(const Graph &graph, int vertex, const int* colors, bool* available) {
    for (int j = 0; j < graph.vertices[vertex].numNeighbors; j++) {
        int neighbor = graph.vertices[vertex].neighbors[j];
        if (colors[neighbor] != 0) {
            available[colors[neighbor]] = true;
        }
    }
}

void color(const Graph &graph, const int* ordering) {
    int* colors = new int[graph.numVertices];
    bool* available = new bool[graph.numVertices];

    for (int i = 0; i < graph.numVertices; i++) {
        colors[i] = 0;
        available[i] = true;
    }

    if (ordering != nullptr) {
        for (int i = 0; i < graph.numVertices; i++) {
            int vertex = ordering[i];
            markUnavailableColors(graph, vertex, colors, available);
            int color = findSmallestAvailableColor(graph.numVertices, available);
            colors[vertex] = color;
            resetAvailability(graph, vertex, colors, available);
        }
    } else {
        for (int i = 0; i < graph.numVertices; i++) {
            markUnavailableColors(graph, i, colors, available);
            int color = findSmallestAvailableColor(graph.numVertices, available);
            colors[i] = color;
            resetAvailability(graph, i, colors, available);
        }
    }

    for (int i = 0; i < graph.numVertices; i++) {
        printf("%d", colors[i]);
        if (i < graph.numVertices - 1) {
            printf(" ");
        }
    }
    printf("\n");

    delete[] colors;
    delete[] available;
}

void printComplementEdges(const Graph &graph) {
    unsigned long long int totalPossibleEdges = (((unsigned long long int)graph.numVertices) * ((unsigned long long int)graph.numVertices - 1)) / 2;
    int actualEdges = 0;

    for (int i = 0; i < graph.numVertices; i++) {
        actualEdges += graph.vertices[i].numNeighbors;
    }
    actualEdges /= 2; // Each edge was counted twice

    unsigned long long int complementEdges = totalPossibleEdges - actualEdges;
    printf("%llu\n", complementEdges);
}

void printQuestionmark() {
    for (int i = 0; i < 2; ++i) {
        printf("?\n");
    }
}

void printOutput(const Graph &graph) {
    int* ordering = new int[graph.numVertices];
    largestFirstOrdering(graph, ordering); // 1. Degree sequence and order graph by larger first

    printf("%d\n", countComponents(graph)); // 2. Number of components
    printf("%c\n", isBipartite(graph) ? 'T' : 'F'); // 3. Bipartiteness
    printQuestionmark();
    color(graph, nullptr);  // 6. greedy coloring
    color(graph, ordering);  // 7. LF coloring
    printQuestionmark();
    printComplementEdges(graph); // 10. Complement's edges

    delete[] ordering;
}