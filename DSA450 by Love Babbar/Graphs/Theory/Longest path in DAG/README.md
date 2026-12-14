# Longest Path in a DAG (Weighted, Directed)

Computes the **longest** distance from a source vertex `src` to every vertex in a weighted, directed acyclic graph, using the same topological-sort-ordered single relaxation pass as [Shortest Path in a DAG](../Theory/Shortest%20path%20in%20DAG/README.md), just flipped to maximize instead of minimize. Unreachable vertices are left at `INT_MIN` (see Note).

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> maxDistance(int V, int src, vector<vector<int>> &edges)` | Builds a weighted adjacency list, computes a topological order via DFS, then relaxes edges in that order — taking the **maximum** at each step — to produce longest distances from `src`. |
| `void dfs(int node, ...)` | Standard post-order DFS that pushes each node onto `topo` only after all of its neighbors are fully explored, producing a valid topological order when popped from the stack top to bottom. |

## Intuition

This is the mirror image of the [DAG shortest-path](../Theory/Shortest%20path%20in%20DAG/README.md) technique — same topological-order guarantee, opposite optimization direction. In a topological order, every predecessor of a node `u` has already been relaxed by the time `u` is popped, so `dist[u]` is guaranteed final at that point — no node ever needs to be revisited with new information, since a DAG has no cycles to route "back" through. That guarantee holds regardless of whether the relaxation step takes a `min` or a `max`: shortest path keeps the *smallest* distance found so far, longest path keeps the *largest* — `dist[nbr] = max(dist[nbr], dist[node] + weight)` — and both converge to the correct final answer in a single O(V + E) pass, without needing Dijkstra-style repeated re-processing or Bellman-Ford-style multiple full sweeps.

## How it works

1. Build a weighted adjacency list `adj`, where `adj[u]` holds `(v, weight)` pairs for every directed edge `u -> v`.
2. Run DFS from every unvisited vertex (covering disconnected components) to compute a topological order, pushing each node onto the `topo` stack only after all of its neighbors are done.
3. Initialize `dist[src] = 0` and every other `dist[v] = INT_MIN` (unreached — using the "smallest possible" sentinel here, mirroring how the shortest-path version uses `INT_MAX`, so that any real relaxation is guaranteed to win the comparison).
4. Pop nodes off `topo` one at a time (topological order). For each popped `node`:
   - If `dist[node]` is still `INT_MIN`, it was never reached from `src` — skip relaxing its outgoing edges.
   - Otherwise, relax every outgoing edge `(nbrNode, weight)`: `dist[nbrNode] = max(dist[nbrNode], dist[node] + weight)`.
5. Return `dist` (unlike its shortest-path sibling, this version does **not** convert unreached entries to `-1` — see Note).

## Dry run

Edges: `[[0,1,2],[0,4,1],[1,2,3],[4,5,4],[2,3,6],[5,3,1]]`, `V = 6`, `src = 0` — the exact same graph used in the [Shortest Path in a DAG README](../Theory/Shortest%20path%20in%20DAG/README.md)'s dry run, to highlight the contrast.

```
0 --2--> 1 --3--> 2 --6--> 3
|                          ^
1                          |
v                          1
4 --4--> 5 -----------------
```

Adjacency list: `0:[(1,2),(4,1)]`, `1:[(2,3)]`, `2:[(3,6)]`, `3:[]`, `4:[(5,4)]`, `5:[(3,1)]`

Topological order (same DFS traversal as the shortest-path example, since it's the same graph): `0, 4, 5, 1, 2, 3`.

**Relaxation pass**, `dist[0] = 0`, all others `INT_MIN` initially:

| Pop | `dist[node]` | Relax neighbors | Resulting updates |
|---|---|---|---|
| `0` | 0 | `1` via weight 2, `4` via weight 1 | `dist[1] = max(-∞, 0+2) = 2`, `dist[4] = max(-∞, 0+1) = 1` |
| `4` | 1 | `5` via weight 4 | `dist[5] = max(-∞, 1+4) = 5` |
| `5` | 5 | `3` via weight 1 | `dist[3] = max(-∞, 5+1) = 6` |
| `1` | 2 | `2` via weight 3 | `dist[2] = max(-∞, 2+3) = 5` |
| `2` | 5 | `3` via weight 6 | `dist[3] = max(6, 5+6=11) = **11**` (improves — the path via `1→2→3` is *longer*) |
| `3` | 11 | none | — |

Final `dist = [0, 2, 5, 11, 1, 5]`. Contrast with the shortest-path version's result on the identical graph, `[0, 2, 5, 6, 1, 5]` — every value matches except `dist[3]`: shortest path picks the cheaper route into `3` (via `5`, total `6`), while longest path picks the pricier one (via `2`, total `11`) — exactly the `min` vs `max` relaxation choice playing out on the one node with two incoming paths.

## Complexity

- Time: O(V + E) — O(V + E) for the DFS-based topological sort, O(V + E) for the single relaxation pass
- Space: O(V + E) for the adjacency list, plus O(V) for `visited`, `topo`, and `dist`

## Note

Unlike its [Shortest Path in a DAG](../Theory/Shortest%20path%20in%20DAG/README.md) sibling (which converts unreached `INT_MAX` entries to `-1` before returning), this version returns raw `INT_MIN` for any vertex unreachable from `src`, with no such conversion. A caller expecting `-1` as the "unreachable" marker (as the sibling file provides) would need to check for `INT_MIN` instead here.
