# DFS Traversal of a Graph

Implements Depth-First Search (DFS) traversal of an undirected graph given as an adjacency list, handling disconnected components.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> dfs(vector<vector<int>> &adj)` | Runs DFS across all components of the graph and returns the combined traversal order. |
| `void dfsHelper(int node, vector<vector<int>> &adj, map<int, bool> &visited, vector<int> &dfsTraversal)` | Recursively visits `node`, marking it visited and appending it to `dfsTraversal` before recursing into unvisited neighbors. |

## How it works

1. `dfs()` iterates over every vertex `0..n-1`. For each unvisited vertex, it calls `dfsHelper` — this ensures disconnected components are all covered.
2. `dfsHelper()` marks the current node visited, records it, then recurses into each unvisited neighbor (standard recursive DFS).

## Complexity

- Time: O(V + E)
- Space: O(V) for the visited map and recursion stack
