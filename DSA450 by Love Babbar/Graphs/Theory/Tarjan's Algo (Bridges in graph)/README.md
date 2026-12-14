# Tarjan's Algorithm — Bridges in a Graph

Determines whether a specific edge `(c, d)` is a **bridge** — an edge whose removal would increase the number of connected components (i.e. it's the *only* connection between the two sides it joins) — in an undirected graph, by running a single Tarjan's-algorithm DFS pass that collects *every* bridge in the graph, then checking whether the queried edge is among them.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool isBridge(int V, vector<vector<int>> &edges, int c, int d)` | Builds an adjacency list, runs `dfs()` from every unvisited vertex to populate `bridges` with every bridge edge in the graph, then scans `bridges` for a match to `(c, d)` (in either order). |
| `void dfs(int node, int parent, vector<int> &vis, vector<vector<int>> &adj, vector<int> &t_in, vector<int> &low, vector<vector<int>> &bridges)` | Standard Tarjan bridge-finding DFS: computes `t_in[node]` (discovery time) and `low[node]` (earliest discovery time reachable from `node`'s subtree via at most one back edge), appending to `bridges` whenever a child's subtree can't reach back at or above `node`. |

## Intuition

An edge `(u, v)` (with `v` a child of `u` in the DFS tree) is a bridge exactly when `v`'s entire subtree has **no other way** back to `u` or any of `u`'s ancestors — if it did, removing `(u, v)` wouldn't disconnect anything, since that alternate path (a back edge) would still hold the two sides together. Tarjan's algorithm detects this with two values per node, computed via DFS:

- **`t_in[node]`** — the timestamp at which `node` was first discovered.
- **`low[node]`** — the *earliest* `t_in` value reachable from `node`'s subtree, allowed to use at most one back edge (an edge to an already-visited ancestor) after descending through tree edges.

While exploring a tree edge `node → it`, after the recursive call into `it` returns, `low[node]` is updated with `low[it]` — `node` can reach anything `it`'s subtree can reach. The bridge check is then: **if `low[it] > t_in[node]`**, nothing in `it`'s subtree can reach back to `node` or higher, so the edge `node–it` is the sole link holding that subtree to the rest of the graph — a bridge, recorded into `bridges`. If instead `low[it] <= t_in[node]`, some node in `it`'s subtree has a back edge reaching `node` or an ancestor of it, so removing `node–it` wouldn't disconnect anything.

While exploring a **back edge** (a neighbor that's already visited and isn't the parent), `low[node]` is updated with `t_in[it]`, not `low[it]` — `it` is still an active ancestor on the recursion stack (its own `dfs` call hasn't returned), so its `low[it]` isn't finalized yet; only its (already-fixed) discovery time `t_in[it]` is safe to use here.

## How it works

1. `isBridge()` builds an undirected adjacency list from `edges`, and resets `timer` to `0` (so repeated calls on different graphs don't carry over stale timestamps).
2. It runs `dfs()` from every unvisited vertex, to cover disconnected components — each call accumulates any bridges it finds into the shared `bridges` list.
3. `dfs(node, parent, ...)` marks `node` visited and stamps `t_in[node] = low[node] = timer++`. For each neighbor `it`:
   - If `it` is the edge just arrived from (`it == parent`), skip it.
   - If `it` is unvisited (a **tree edge**): recurse into it, then set `low[node] = min(low[node], low[it])`. If `low[it] > t_in[node]`, push `{it, node}` onto `bridges`.
   - If `it` is already visited (a **back edge**): set `low[node] = min(low[node], t_in[it])`.
4. Back in `isBridge()`, scan `bridges` for an entry matching `{c, d}` or `{d, c}` and return `true` on a match; otherwise return `false` once the scan completes.

## Dry run

Edges: `[[0,1],[1,2],[2,0],[1,3],[3,4]]`, `V = 5`, query `isBridge(5, edges, 1, 3)`

```
0 — 1 — 3 — 4
 \ /
  2
```

Adjacency list: `0:[1,2]`, `1:[0,2,3]`, `2:[1,0]`, `3:[1,4]`, `4:[3]`

DFS from `0` (`parent = -1`):

| Call | `t_in` | `low` (after processing) | Notes |
|---|---|---|---|
| `dfs(0, -1)` | `t_in[0]=0` | `low[0]=0` | visits neighbor `1` (tree edge) |
| `dfs(1, 0)` | `t_in[1]=1` | `low[1]=0` | visits `0` (parent, skip), `2` (tree edge), `3` (tree edge) |
| `dfs(2, 1)` | `t_in[2]=2` | `low[2]=0` | visits `1` (parent, skip), `0` (back edge) → `low[2]=min(2, t_in[0]=0)=0` |
| *(back in `dfs(1,0)`)* | | `low[1]=min(0, low[2]=0)=0` | bridge check: `low[2]=0 > t_in[1]=1`? **no** — `1–2` not a bridge |
| `dfs(3, 1)` | `t_in[3]=3` | `low[3]=3` | visits `1` (parent, skip), `4` (tree edge) |
| `dfs(4, 3)` | `t_in[4]=4` | `low[4]=4` | only neighbor `3` is the parent — nothing else to do |
| *(back in `dfs(3,1)`)* | | `low[3]=min(3, low[4]=4)=3` | bridge check: `low[4]=4 > t_in[3]=3`? **yes** — push `{4, 3}` into `bridges` |
| *(back in `dfs(1,0)`)* | | `low[1]=min(0, low[3]=3)=0` | bridge check: `low[3]=3 > t_in[1]=1`? **yes** — push `{3, 1}` into `bridges` |
| *(back in `dfs(0,-1)`)* | | `low[0]=min(0, low[1]=0)=0` | bridge check: `low[1]=0 > t_in[0]=0`? **no** — `0–1` not a bridge; then visits `2` (back edge) → `low[0]=min(0, t_in[2]=2)=0` |

`bridges = [{4,3}, {3,1}]`. Scanning for `(c,d) = (1,3)`: `{3,1}` matches (`u==d && v==c`) → `isBridge` returns `true`.

Verified by compiling and running the fixed code against this graph: `isBridge(1,3) = 1`, `isBridge(3,4) = 1` (also a bridge), `isBridge(0,1) = 0` (part of the `0-1-2` triangle, not a bridge) — matching the expected structure exactly.

## Complexity

- Time: O(V + E) — a single DFS pass populates `bridges` (each bridge pushed once), followed by an O(E) scan through it
- Space: O(V) for `vis`, `t_in`, `low`, plus O(V) recursion stack depth, plus O(E) worst case for `bridges`

## Bugs fixed

The original file had four issues that made it non-functional (never returned a value, and if it had, would have computed wrong bridges):
1. **`timer` never advanced.** `t_in[node] = low[node] = timer;` read the same value (`0`) for every node, since nothing ever incremented `timer`. Every node ended up with identical `t_in`/`low`, so the bridge condition `low[it] > t_in[node]` could never fire. Fixed by incrementing on assignment: `t_in[node] = low[node] = timer++;`.
2. **Back edges used the wrong value.** `low[node] = min(low[node], low[it])` in the back-edge branch used `low[it]`, but `it` (an ancestor still on the DFS call stack) doesn't have a finalized `low` value yet — using it can under-count `low[node]`, causing real bridges to be missed. Fixed to use the ancestor's fixed discovery time instead: `low[node] = min(low[node], t_in[it])`.
3. **Disconnected components were never explored.** `isBridge()` called `dfs(0, -1, ...)` exactly once, so any component not reachable from vertex `0` was never visited, and any bridge inside it would never be found. Fixed by looping over every vertex and calling `dfs()` on each unvisited one.
4. **No result was ever produced.** `isBridge()` populated `bridges` but never inspected it, and had no `return` statement despite a `bool` return type (undefined behavior if it somehow avoided a compile error). Fixed by scanning `bridges` for an entry matching `{c, d}`/`{d, c}` and returning `true`/`false` accordingly.
