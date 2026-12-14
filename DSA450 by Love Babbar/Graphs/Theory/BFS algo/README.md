# BFS Traversal of a Graph

Implements Breadth-First Search (BFS) traversal of an undirected graph given as an adjacency list, handling disconnected components.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> bfs(vector<vector<int>> &adj)` | Runs BFS across all components of the graph and returns the combined traversal order. |
| `void bfsHelper(int node, vector<vector<int>> &adj, map<int, bool> &visited, vector<int> &bfsTraversal)` | Performs BFS starting from `node`, marking visited nodes and appending them to `bfsTraversal`. |

## How it works

1. `bfs()` iterates over every vertex `0..n-1`. For each unvisited vertex, it calls `bfsHelper` — this ensures disconnected components are all covered.
2. `bfsHelper()` runs standard queue-based BFS: mark the start node visited, enqueue it, then repeatedly dequeue a node, record it, and enqueue any unvisited neighbors.

## Complexity

- Time: O(V + E)
- Space: O(V) for the visited map and queue
