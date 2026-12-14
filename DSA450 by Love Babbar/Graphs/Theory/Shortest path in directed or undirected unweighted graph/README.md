# Shortest Path in Undirected Graph (Unweighted)

Finds the shortest path (fewest edges) between `src` and `dest` in an unweighted undirected graph given as an edge list, using BFS with parent tracking, and returns the path itself, not just its length.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> shortestPath(int V, vector<vector<int>> &edges, int src, int dest)` | Builds an adjacency list, runs `bfs()` from `src` to compute parents, then reconstructs the `src → dest` path by walking parent pointers backward from `dest`. |
| `void bfs(int src, vector<vector<int>> &adj, vector<bool> &visited, vector<int> &parent)` | Standard queue-based BFS from `src` that records, for every reachable node, which node first discovered it (`parent`). |

## Intuition

BFS explores a graph level by level, so the first time any node is reached, it's necessarily been reached via a shortest (fewest-edges) path from the source — that's the core guarantee that makes BFS the right tool for unweighted shortest paths. Recording *who* discovered each node (its `parent` in the BFS tree) as it happens is enough to reconstruct the actual path afterward: starting from `dest` and repeatedly following `parent` traces the shortest path backward one edge at a time, all the way to `src` (whose own parent is `-1`, the sentinel that stops the walk).

## How it works

1. `shortestPath()` converts the edge list into an adjacency list (undirected, so each edge is added both ways).
2. It runs `bfs(src, ...)`, which does standard BFS: mark `src` visited with `parent[src] = -1`, then repeatedly dequeue a node and, for every unvisited neighbor, mark it visited, record the dequeued node as its `parent`, and enqueue it.
3. If `dest` was never marked visited, it's unreachable from `src` — return an empty vector.
4. Otherwise, reconstruct the path by starting at `currNode = dest` and repeatedly appending `currNode` to `ans` then moving to `parent[currNode]`, stopping when `currNode` becomes `-1` (i.e. after `src`, whose parent is `-1`, has been appended). This builds the path in `dest → src` order.
5. Reverse `ans` to get it in `src → dest` order and return it.

## Dry run

Edges: `[[0,1],[0,2],[1,3],[2,3],[3,4]]`, `V = 5`, `src = 0`, `dest = 4`

```
0 — 1
|   |
2 — 3 — 4
```

Adjacency list: `0:[1,2]`, `1:[0,3]`, `2:[0,3]`, `3:[1,2,4]`, `4:[3]`

BFS from `0`:

| Step | Dequeue | Neighbors processed | New `visited` | `parent` updates |
|---|---|---|---|---|
| start | — | — | `{0}` | `parent[0] = -1` |
| 1 | `0` | 1, 2 (both unvisited) | `{0,1,2}` | `parent[1]=0`, `parent[2]=0` |
| 2 | `1` | 0 (visited), 3 (unvisited) | `{0,1,2,3}` | `parent[3]=1` |
| 3 | `2` | 0 (visited), 3 (visited) | `{0,1,2,3}` | — |
| 4 | `3` | 1 (visited), 2 (visited), 4 (unvisited) | `{0,1,2,3,4}` | `parent[4]=3` |
| 5 | `4` | 3 (visited) | `{0,1,2,3,4}` | — |

`dest = 4` is visited, so reconstruct: `currNode=4` → append `4`, move to `parent[4]=3` → append `3`, move to `parent[3]=1` → append `1`, move to `parent[1]=0` → append `0`, move to `parent[0]=-1` → stop.

`ans = [4, 3, 1, 0]` → reversed → `[0, 1, 3, 4]`, the shortest `src → dest` path (3 edges — note `2` is skipped even though it's also adjacent to both `0` and `3`, because `3` was already reached via `1` by the time `2` got dequeued).

## Complexity

- Time: O(V + E) for the BFS, O(path length) ≤ O(V) for reconstruction
- Space: O(V) for `visited`, `parent`, and the queue
