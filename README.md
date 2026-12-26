# Algorithms Coursework

Three C++20 projects and six laboratory exercises from an algorithms course at Gdańsk University of Technology.

## Projects

| Project | What it implements |
| --- | --- |
| [Hex Board Analyzer](projects/hex-board-analyzer/README.md) | Parses text-based Hex positions, checks board validity, finds winning connections with depth-first search, and searches for wins in one or two moves under different opponent assumptions. |
| [Expression Calculator](projects/expression-calculator/README.md) | Converts infix expressions to Reverse Polish Notation and evaluates them with stacks implemented using a custom linked list. |
| [Graph Analyzer](projects/graph-analyzer/README.md) | Computes degree sequences and connected components, checks bipartiteness, and compares greedy coloring in input order with Largest First coloring. |

The [Hex analyzer](projects/hex-board-analyzer/README.md#example) can check whether a board position has a winner or whether a player can win within two moves. The [calculator](projects/expression-calculator/README.md#example) shows the postfix form of an expression before evaluating it. The [graph analyzer](projects/graph-analyzer/README.md#example) can color a conflict graph, for example to assign non-overlapping exam slots.

Each project has a separate CMake configuration, sample input, and build instructions.

## Laboratory exercises

| Lab | Topic |
| --- | --- |
| [01](labs/algo_lab01/) | Polygon area using the shoelace formula |
| [02](labs/algo_lab02/) | Bubble sort with length-first and lexicographic comparison |
| [03](labs/algo_lab03/) | 0/1 knapsack using dynamic programming |
| [04](labs/algo_lab04/) | Cycle graph recognition using degree checks and graph traversal |
| [05](labs/algo_lab05/) | Detection of induced claws (three pairwise nonadjacent neighbors of a vertex) |
| [06](labs/algo_lab06/) | Recursive palindrome generation over a fixed alphabet |
