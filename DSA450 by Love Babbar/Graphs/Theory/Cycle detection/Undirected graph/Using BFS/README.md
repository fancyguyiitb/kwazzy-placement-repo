# Cycle Detection in Undirected Graph (BFS)

Detects whether an undirected graph contains a cycle, using BFS and parent tracking, given the graph as an edge list.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool isCycle(int V, vector<vector<int>>& edges)` | Builds an adjacency list from `edges`, then runs BFS on every unvisited component to check for a cycle. Returns `true` if any component contains a cycle. |
| `bool bfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, unordered_map<int,int> &parent)` | Runs BFS from `node`, tracking each visited node's parent. Returns `true` if a back edge (a visited neighbor that isn't the current node's parent) is found. |

## How it works

1. `isCycle()` converts the edge list into an adjacency list (undirected, so each edge is added both ways).
2. It iterates over all vertices `0..V-1`, running `bfs()` on any unvisited vertex to cover disconnected components.
3. `bfs()` performs standard BFS while recording each node's parent. For every neighbor of the current node:
   - If the neighbor is already visited **and** is not the current node's parent, a back edge exists → cycle found.
   - Otherwise, if unvisited, mark it visited, record its parent, and enqueue it.

## Complexity

- Time: O(V + E)
- Space: O(V) for the visited/parent maps and queue
