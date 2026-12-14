# Cycle Detection in Undirected Graph (DFS)

Detects whether an undirected graph contains a cycle, using DFS and parent tracking, given the graph as an edge list.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool isCycle(int V, vector<vector<int>>& edges)` | Builds an adjacency list from `edges`, then runs DFS on every unvisited component to check for a cycle. Returns `true` if any component contains a cycle. |
| `bool dfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, unordered_map<int,int> &parent)` | Recursively visits `node`, tracking its parent. Returns `true` if a back edge (a visited neighbor that isn't the current node's parent) is found. |

## How it works

1. `isCycle()` converts the edge list into an adjacency list (undirected, so each edge is added both ways).
2. It iterates over all vertices `0..V-1`, running `dfs()` on any unvisited vertex to cover disconnected components, initializing that vertex's parent to `-1`.
3. `dfs()` marks the current node visited, then for each neighbor:
   - If the neighbor is already visited **and** is not the current node's parent, a back edge exists → cycle found.
   - Otherwise, if unvisited, record its parent and recurse into it.

## Complexity

- Time: O(V + E)
- Space: O(V) for the visited/parent maps and recursion stack
