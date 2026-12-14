# Shortest Path in a DAG (Weighted, Directed)

Computes the shortest distance from a fixed source (vertex `0`) to every vertex in a weighted **directed acyclic graph**, using a topological-sort-ordered single relaxation pass instead of Dijkstra or Bellman-Ford, given the graph as a list of `[u, v, weight]` edges.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> shortestPath(int V, vector<vector<int>>& edges)` | Builds a weighted adjacency list, computes a topological order via DFS, then relaxes edges in that order to produce shortest distances from vertex `0`. Unreachable vertices get `-1`. |
| `void dfs(int node, vector<int>& visited, vector<vector<pair<int,int>>>& adj, stack<int>& topo)` | Standard post-order DFS that pushes each node onto `topo` only after all of its neighbors are fully explored (same technique as the [DFS topological sort](../Topological%20Sort%20%28V.%20Imp.%29/Using%20DFS/README.md) solution), producing a valid topological order when popped from the stack top to bottom. |

## Intuition

On a general weighted graph, computing shortest paths needs either Dijkstra (repeatedly picking the closest unfinalized node, for non-negative weights) or Bellman-Ford (relaxing every edge `V-1` times, to handle arbitrary orderings and negative weights) — both because a node's shortest distance might still improve after it's first processed, as more of the graph is discovered.

A DAG removes that uncertainty entirely. In a topological order, by the time a node `u` is popped, **every** edge that could still contribute to lowering `dist[u]` has *already* been relaxed — because any such edge would have to come from some predecessor, and in a topological order every predecessor of `u` appears before `u`. So `dist[u]` is already final the moment it's popped, and it only needs to be *pushed forward* once: relax every outgoing edge `u -> v` exactly once (`dist[v] = min(dist[v], dist[u] + weight)`), then never touch `u` again. This gives an O(V + E) algorithm — no priority queue, no repeated relaxation, and it works even with negative edge weights (something Dijkstra can't handle), precisely because "no cycles" is what guarantees a node is never revisited with new information.

## How it works

1. Build a weighted adjacency list `adj`, where `adj[u]` holds `(v, weight)` pairs for every directed edge `u -> v`.
2. Run DFS from every unvisited vertex (covering disconnected components) to compute a topological order, pushing each node onto the `topo` stack only after all of its neighbors are done — so the stack's top holds the "most upstream" (safest-to-process-first) node once fully built.
3. Initialize `dist[0] = 0` and every other `dist[v] = INT_MAX` (unreached).
4. Pop nodes off `topo` one at a time — this yields nodes in topological order (source-side first). For each popped `node`:
   - If `dist[node]` is still `INT_MAX`, it was never reached from the source — skip relaxing its outgoing edges (there's nothing valid to propagate).
   - Otherwise, relax every outgoing edge `(neighbor, weight)`: `dist[neighbor] = min(dist[neighbor], dist[node] + weight)`.
5. Convert any distance still at `INT_MAX` (never reached) to `-1`, and return `dist`.

## Dry run

Edges: `[[0,1,2],[0,4,1],[1,2,3],[4,5,4],[2,3,6],[5,3,1]]`, `V = 6`

```
0 --2--> 1 --3--> 2 --6--> 3
|                          ^
1                          |
v                          1
4 --4--> 5 -----------------
```

Adjacency list: `0:[(1,2),(4,1)]`, `1:[(2,3)]`, `2:[(3,6)]`, `3:[]`, `4:[(5,4)]`, `5:[(3,1)]`

**Topological order** (one valid DFS order): `0, 4, 5, 1, 2, 3` — check it satisfies every edge's `u` before `v`: `0→1`, `0→4`, `1→2`, `4→5`, `2→3`, `5→3` all hold.

**Relaxation pass**, `dist[0] = 0`, all others `INT_MAX` initially:

| Pop | `dist[node]` | Relax neighbors | Resulting updates |
|---|---|---|---|
| `0` | 0 | `1` via weight 2, `4` via weight 1 | `dist[1] = min(∞, 0+2) = 2`, `dist[4] = min(∞, 0+1) = 1` |
| `4` | 1 | `5` via weight 4 | `dist[5] = min(∞, 1+4) = 5` |
| `5` | 5 | `3` via weight 1 | `dist[3] = min(∞, 5+1) = 6` |
| `1` | 2 | `2` via weight 3 | `dist[2] = min(∞, 2+3) = 5` |
| `2` | 5 | `3` via weight 6 | `dist[3] = min(6, 5+6=11) = 6` (unchanged — the path via `4→5→3` is shorter) |
| `3` | 6 | none | — |

Final `dist = [0, 2, 5, 6, 1, 5]` — no `INT_MAX` entries remain, so nothing is converted to `-1`.

This also shows why processing in topological order matters: `3` is reached via two different incoming edges (`2→3` weight 6, and `5→3` weight 1), and by the time `3` is finally popped and would relax its own (empty) outgoing edges, both of those updates have already landed — there's no need, and no correct way, to revisit `2` or `5` afterward.

## Complexity

- Time: O(V + E) — O(V + E) for the DFS-based topological sort, O(V + E) for the single relaxation pass
- Space: O(V + E) for the adjacency list, plus O(V) for `visited`, `topo`, and `dist`

## Note

`shortestPath()` always computes distances from a hardcoded source, vertex `0` (`int src = 0;` on line 41) — it doesn't accept a `src` parameter, so it can't be used to find shortest paths from an arbitrary starting vertex without modification.
