# Articulation Points in a Graph

Finds every **articulation point** (cut vertex) in an undirected graph — a vertex whose removal (along with its incident edges) increases the number of connected components — using a single Tarjan's-style DFS pass with discovery-time (`tin`) and low-link (`low`) values. Returns `{-1}` if there are none.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> articulationPoints(int V, vector<vector<int>>& edges)` | Builds an adjacency list, runs `dfs()` from every unvisited vertex to mark `isAP`, then collects and returns every vertex flagged as an articulation point (or `{-1}` if none exist). |
| `void dfs(int node, int parent, vector<vector<int>>& adj, vector<int>& vis, vector<int>& tin, vector<int>& low, vector<int>& isAP)` | Computes `tin`/`low` exactly as in [Tarjan's bridge-finding algorithm](../Tarjan's%20Algo%20(Bridges%20in%20graph)/README.md), additionally tracking DFS-tree child count to flag both root and non-root articulation points. |

## Intuition

This is the vertex-removal counterpart to [bridge-finding](../Tarjan's%20Algo%20(Bridges%20in%20graph)/README.md) (edge-removal), and shares its entire `tin`/`low` machinery — the difference is subtle but important:

- **Non-root case**: `node` (not the DFS root) is an articulation point if it has some DFS-tree child `nbr` whose subtree has no way back to `node`'s **strict ancestors** — i.e. `low[nbr] >= tin[node]` (note: `>=`, not `>` as in the bridge condition). Using `>=` instead of `>` is exactly the difference between "cut the edge" and "cut the vertex": a bridge only requires the child's subtree to fail to reach *past* `node` (a back edge landing exactly on `node` is fine, since the edge `node–nbr` still exists). But removing `node` itself also removes `node`'s own slot as a landing point — so even a back edge that only reaches back to `node` (`low[nbr] == tin[node]`) isn't enough to save the child's subtree from disconnection once `node` is gone. That's why the vertex condition is inclusive (`>=`) where the edge condition is strict (`>`).
- **Root case**: the DFS root has no ancestors, so the general condition above doesn't apply to it (there's no "back to an ancestor" to fail at). Instead, the root is an articulation point exactly when it has **more than one child** in the DFS tree — if the root only has one child, removing the root still leaves everything below that single child connected together; but with two or more DFS-tree children, those children's subtrees are only connected to each other *through* the root (any back edges could only reach children of the same subtree, never cross between separate DFS-tree branches at the root, since a back edge always points to an ancestor, and the root's other subtree isn't an ancestor of this one). Remove the root, and those subtrees fall apart into separate components.

## How it works

1. `articulationPoints()` builds an undirected adjacency list, resets `timer`, and runs `dfs()` from every unvisited vertex (covering disconnected components).
2. `dfs(node, parent, ...)` marks `node` visited, stamps `tin[node] = low[node] = timer++`, and tracks `children` (DFS-tree children of `node`). For each neighbor `nbr`:
   - If `nbr == parent`, skip (don't treat the edge just arrived from as a back edge).
   - If `nbr` is unvisited (a **tree edge**): increment `children`, recurse into it, then update `low[node] = min(low[node], low[nbr])`. If `node` is not the root (`parent != -1`) and `low[nbr] >= tin[node]`, mark `isAP[node] = 1`.
   - If `nbr` is already visited (a **back edge**): update `low[node] = min(low[node], tin[nbr])`.
3. After processing all neighbors, if `node` **is** the root (`parent == -1`) and it accumulated more than one DFS-tree child, mark `isAP[node] = 1`.
4. Back in `articulationPoints()`, collect every vertex with `isAP[i] == 1` into `ans`. If `ans` is empty, return `{-1}`; otherwise return `ans`.

## Dry run

Edges: `[[0,1],[1,2],[2,0],[1,3],[3,4]]`, `V = 5` (same triangle-plus-tail graph as the [Tarjan's bridges README](../Tarjan's%20Algo%20(Bridges%20in%20graph)/README.md), for direct comparison)

```
0 — 1 — 3 — 4
 \ /
  2
```

Adjacency list: `0:[1,2]`, `1:[0,2,3]`, `2:[1,0]`, `3:[1,4]`, `4:[3]`

DFS from `0` (`parent = -1`):

| Call | `tin` | `low` (final) | `children` | AP check |
|---|---|---|---|---|
| `dfs(0, -1)` | `tin[0]=0` | `low[0]=0` | `1` (only child `1`; neighbor `2` is a back edge, not a tree edge) | root check: `children=1`, not `>1` → **not AP** |
| `dfs(1, 0)` | `tin[1]=1` | `low[1]=0` | `2` (children `2` and `3`) | non-root check fires twice — see below |
| `dfs(2, 1)` | `tin[2]=2` | `low[2]=0` (via back edge to `0`) | `0` | leaf, nothing to check |
| `dfs(3, 1)` | `tin[3]=3` | `low[3]=3` | `1` (child `4`) | `low[4]=4 >= tin[3]=3` → **`isAP[3]=1`** |
| `dfs(4, 3)` | `tin[4]=4` | `low[4]=4` | `0` | leaf, nothing to check |

Working back up: after child `2` returns, `low[1]=min(1,low[2]=0)=0`; check `low[2]=0 >= tin[1]=1`? no — not flagged via this child. After child `3` returns, `low[1]=min(0,low[3]=3)=0`; check `low[3]=3 >= tin[1]=1`? **yes** → `isAP[1]=1`.

Final: `isAP = [0,1,0,1,0]` → `ans = [1, 3]`.

This matches intuition directly: removing vertex `1` splits the graph into `{0,2}` and `{3,4}`; removing vertex `3` splits off `{4}`. Vertex `0` is *not* an articulation point despite sitting in a cycle with `1` and `2` — the triangle gives `2` (and, through it, the rest of the `0`-side) an alternate route that doesn't depend on `0` or `1` individually within that triangle, and `0` itself has only one DFS-tree child, so the root condition doesn't flag it either.

## Complexity

- Time: O(V + E) — a single DFS pass
- Space: O(V) for `vis`, `tin`, `low`, `isAP`, plus O(V) recursion stack depth
