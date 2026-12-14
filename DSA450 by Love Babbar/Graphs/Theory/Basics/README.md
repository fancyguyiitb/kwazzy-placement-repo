# Create a Graph and Print It

Implements an undirected graph using an adjacency list, built from `vector<vector<int>>`.

## Class: `Graph`

| Member | Description |
|---|---|
| `Graph(int V)` | Constructs a graph with `V` vertices and an empty adjacency list. |
| `void addEdge(int v, int w)` | Adds an undirected edge between vertices `v` and `w`. |
| `void printGraph()` | Prints each vertex followed by its list of adjacent vertices. |

## Example

The `main()` function builds a 5-vertex graph with edges:

```
0-1, 0-4, 1-2, 1-3, 1-4, 2-3, 3-4
```

### Output

```
0: 1 4
1: 0 2 3 4
2: 1 3
3: 1 2 4
4: 0 1 3
```

## Build & Run

```sh
g++ -std=c++17 -o create_graph create_graph.cpp
./create_graph
```

## Complexity

- `addEdge`: O(1)
- `printGraph`: O(V + E)
- Space: O(V + E)
