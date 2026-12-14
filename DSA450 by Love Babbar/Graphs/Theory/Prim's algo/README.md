# Prim's Algorithm (Minimum Spanning Tree)

Finds the total weight of a Minimum Spanning Tree (MST) of a weighted, undirected, connected graph, by growing a single tree outward from vertex `0` one cheapest-frontier-edge at a time, using a `key` array (cheapest known edge weight to attach each not-yet-included vertex) and a linear scan instead of a priority queue.

## Class: `Solution`

| Member | Description |
|---|---|
| `int spanningTree(int V, vector<vector<int>>& edges)` | Builds a weighted adjacency list, then repeatedly picks the not-yet-included vertex with the smallest `key` value, includes it in the MST, and updates its neighbors' `key`/`parent` if a cheaper connecting edge was just discovered. Returns the total MST weight. |

## Intuition

Where [Kruskal's algorithm](../Kruskal's%20algo/README.md) works globally — sort *all* edges by weight and greedily add any that don't close a cycle — Prim's algorithm works locally: it maintains one growing tree (starting from a single vertex) and, at every step, adds whichever edge is cheapest **among those that cross the current boundary** between "already in the tree" and "not yet in the tree." That greedy local choice is safe for the same underlying reason Kruskal's is (the MST cut property): the cheapest edge crossing any cut of the graph must belong to *some* MST, and the boundary between the grown tree and the rest of the graph is exactly such a cut.

Three arrays track the state of this growth:
- **`mst[v]`** — has vertex `v` already been pulled into the tree?
- **`key[v]`** — the cheapest edge weight discovered *so far* that could attach `v` to the current tree (`INT_MAX` if no such edge is known yet).
- **`parent[v]`** — which tree vertex that cheapest edge connects `v` to.

Each round, the algorithm scans for the not-yet-included vertex with the smallest `key` (that's the cheapest way to extend the tree right now), includes it, and then — because the tree's boundary just changed — re-checks whether any of its edges offer a *cheaper* way to reach still-excluded neighbors than what was previously known, updating `key`/`parent` where they do. This is the same "relax edges from the newly finalized node" pattern seen in [Dijkstra's algorithm](../Dijkstra's%20algo/README.md), except here the quantity being minimized per step is "cost of the next edge added to the tree," not "cumulative distance from a source."

## How it works

1. Build the weighted adjacency list (undirected — each edge added both ways).
2. Initialize `key[0] = 0` (start growing from vertex `0`) and every other `key[v] = INT_MAX`; `parent[0] = -1`; `mst[v] = false` for all `v`.
3. Repeat `V` times (once per vertex to be included):
   - Linear-scan all vertices to find the not-yet-included (`mst[v] == false`) vertex `u` with the smallest `key[u]` — this is the cheapest way to grow the tree right now.
   - Mark `mst[u] = true` (finalize `u` into the tree).
   - For every neighbor `nbr` of `u` via edge weight `wt`: if `nbr` isn't in the tree yet and `wt < key[nbr]`, a cheaper way to eventually attach `nbr` has just been found — update `key[nbr] = wt` and `parent[nbr] = u`.
4. After all `V` vertices are included, each vertex `i` from `1` to `V-1` contributes the edge `(parent[i], i)` with weight `key[i]` to the spanning tree — sum all `key[i]` values (`i >= 1`) to get the total MST weight.

## Dry run

Edges: `[[0,1,10],[0,2,6],[0,3,5],[1,3,15],[2,3,4]]`, `V = 4` (same graph as the [Kruskal's algorithm README](../Kruskal's%20algo/README.md), for direct comparison)

Adjacency list: `0:[(10,1),(6,2),(5,3)]`, `1:[(10,0),(15,3)]`, `2:[(6,0),(4,3)]`, `3:[(5,0),(15,1),(4,2)]`

Initial: `key = [0,∞,∞,∞]`, `mst = [F,F,F,F]`, `parent = [-1,-1,-1,-1]`

| Round | Pick `u` (min key, not in mst) | Mark `mst[u]=true` | Relax neighbors | `key` after | `parent` after |
|---|---|---|---|---|---|
| 1 | `0` (key 0) | `mst=[T,F,F,F]` | `1`: `10<∞`→update; `2`: `6<∞`→update; `3`: `5<∞`→update | `[0,10,6,5]` | `[-1,0,0,0]` |
| 2 | `3` (key 5, smallest among 1,2,3) | `mst=[T,F,F,T]` | `0`: in mst, skip; `1`: `15<10`? no; `2`: `4<6`→update | `[0,10,4,5]` | `[-1,0,3,0]` |
| 3 | `2` (key 4, smallest among 1,2) | `mst=[T,F,T,T]` | `0`: in mst, skip; `3`: in mst, skip | `[0,10,4,5]` | `[-1,0,3,0]` |
| 4 | `1` (key 10, only one left) | `mst=[T,T,T,T]` | `0`, `3`: both in mst, skip | `[0,10,4,5]` | `[-1,0,3,0]` |

Spanning tree edges (`i = 1..3`): `(parent[1]=0, 1, key[1]=10)`, `(parent[2]=3, 2, key[2]=4)`, `(parent[3]=0, 3, key[3]=5)`.

Total weight: `10 + 4 + 5 = 19` — matching Kruskal's result of `19` on the identical graph (both algorithms always agree on the MST *weight*, though they can select a different, equally-optimal set of edges when ties or multiple valid MSTs exist).

## Complexity

- Time: O(V²) — the linear scan to find the minimum `key` runs `V` times, each scanning up to `V` vertices; the neighbor-relaxation work across all rounds totals O(E). (Using a min-heap keyed on `key[v]` instead of a linear scan brings this down to O(E log V), the same asymptotic bound as heap-based Dijkstra.)
- Space: O(V) for `parent`, `mst`, `key`, plus O(V + E) for the adjacency list
