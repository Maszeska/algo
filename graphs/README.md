# Graph Analyzer

A C++ command-line program that reads undirected graphs as adjacency lists and reports structural properties and vertex colorings.

## What it computes

| Result | Method |
| --- | --- |
| Degree sequence | Sorts vertices by descending degree using quicksort with a median-of-three pivot. |
| Connected component count | Starts a depth-first traversal at each unvisited vertex. |
| Bipartiteness | Uses breadth-first search to test whether adjacent vertices can be assigned to opposite groups. Prints `T` or `F`. |
| Greedy coloring | Visits vertices in input order and assigns the smallest color available at each vertex. |
| Largest First coloring | Uses the same greedy rule after ordering vertices by descending degree. |
| Number of edges in the complement | Subtracts the edge count from the number of possible edges in a simple undirected graph. |

The coloring output lists one color per vertex. Colorings depend on the ordering and can use more colors than the optimal solution. The program also prints `?` in the four positions reserved for unimplemented coursework tasks.

## Example

The first line gives the number of graphs. For each graph, give the number of vertices, then one row per vertex with its degree followed by the indices of its neighbors. The example uses vertices numbered from 1. See [input.txt](input.txt) for more cases.

```text
1
3
1 2
2 1 3
1 2
```

This is the path `1–2–3`. Its expected degree sequence is `2 1 1`. It has one connected component, is bipartite, needs two colors, and its complement has one edge.

A practical interpretation is exam scheduling. Vertices represent exams, edges connect exams that share students, and colors represent time slots. Running both coloring orders shows how the order of assignment can affect a feasible timetable.

## Build and run

Use CMake 3.26 or newer and a C++20 compiler. Run from this directory on macOS or Linux.

```bash
cmake -S . -B build
cmake --build build
./build/graphs < input.txt
```
