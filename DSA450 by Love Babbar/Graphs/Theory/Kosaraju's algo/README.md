# Kosaraju's Algorithm — Counting Strongly Connected Components

Counts the number of **strongly connected components** (SCCs) in a directed graph — maximal groups of vertices where every vertex can reach every other vertex within the group via directed edges — using Kosaraju's two-pass DFS algorithm.

## Class: `Solution`

| Member | Description |
|---|---|
| `int countSCC(int V, vector<vector<int>> &edges)` | Runs a finish-time DFS on the original graph, builds the transpose (edge-reversed) graph, then runs DFS on the transpose in decreasing finish-time order, counting how many separate DFS calls are needed to cover every vertex. |
| `void topo(int node, unordered_map<int,bool> &vis, unordered_map<int,list<int>> &adj, stack<int> &st)` | A plain post-order DFS: visits `node`, recurses into unvisited neighbors, then pushes `node` onto `st` once done. Reused for two different purposes (see below). |

## Intuition

Kosaraju's algorithm rests on two facts about a directed graph's SCCs:

1. If every SCC is collapsed into a single "super-node," the resulting **condensation graph is a DAG** — there are no cycles between distinct SCCs (if there were, they'd all be mutually reachable and would actually be one bigger SCC).
2. In a DFS finish-time ordering, the vertex with the overall **latest finish time always belongs to a "source" SCC** of that condensation DAG — one with no incoming edges from other SCCs. (This falls out of how DFS finish times relate to a topological order of the condensation: a source SCC's finish time can't be trapped "underneath" a later-finishing descendant SCC.)

Reversing every edge in the graph (the **transpose**) turns every "source" SCC of the original condensation into a "sink" SCC of the transposed condensation, and vice versa. So: take the vertex with the latest finish time (guaranteed to be in a source SCC of the *original* graph), and run DFS on the *transpose* graph starting there. Since that SCC is now a sink in the transposed condensation, this DFS has **no way to leak out** into any other SCC — every reachable node from here in the transpose graph is guaranteed to belong to the same SCC. That DFS call therefore discovers exactly one whole SCC, no more and no less. Removing it (marking visited) and repeating with the next-latest unvisited finish time peels off SCCs one at a time, in a valid order, until every vertex has been assigned to some SCC — counting how many DFS calls that takes gives the total number of SCCs.

The same `topo()` helper function does double duty: first as the ordinary post-order DFS that produces the finish-time stack on the original graph, and second — reused unmodified — as the vertex-collecting DFS on the transpose graph (its `st` parameter is just a throwaway `temp` stack there; only the visiting/marking side effect matters on the second pass, not the resulting stack order).

## How it works

1. Build the adjacency list `adj` from `edges` (directed, `u -> v` only, not reversed).
2. Run `topo()` from every unvisited vertex `0..V-1` to produce a finish-time ordering — vertices are pushed onto `st` in the order their DFS calls complete, so `st`'s top holds the vertex that finished *last* (latest finish time) once this pass completes.
3. Build the transpose graph `transpose`, by reversing every edge from `adj` (`adj[i]` containing `nbr` becomes `transpose[nbr]` containing `i`).
4. Clear `vis`, to reuse it for the second DFS pass.
5. Pop vertices off `st` one at a time (this yields vertices in decreasing finish-time order). For each popped `node` that's still unvisited: increment `count`, then run `topo(node, vis, transpose, temp)` on the **transpose** graph — this call visits (and marks as visited) every vertex reachable from `node` in the transpose graph, which — by the intuition above — is exactly the SCC containing `node`.
6. Return `count`, the number of SCCs discovered.

## Dry run

Edges (directed): `[[0,1],[1,2],[2,0],[1,3],[3,4]]`, `V = 5`

```
0 → 1 → 2 → 0   (a 3-cycle: 0,1,2)
    1 → 3 → 4   (a simple chain, no cycle back)
```

Adjacency list: `0:[1]`, `1:[2,3]`, `2:[0]`, `3:[4]`, `4:[]`

**Pass 1 — finish-time DFS from vertex `0`:**

`topo(0)` → visits `1` → visits `2` (whose only neighbor, `0`, is already visited) → **`2` finishes first**, pushed. Back in `topo(1)`, its next neighbor `3` is unvisited → `topo(3)` → visits `4` (no neighbors) → **`4` finishes**, pushed → back in `topo(3)`, **`3` finishes**, pushed. Back in `topo(1)`, no more neighbors → **`1` finishes**, pushed. Back in `topo(0)`, no more neighbors → **`0` finishes last**, pushed.

`st` (bottom → top): `2, 4, 3, 1, 0` — so popping order will be `0, 1, 3, 4, 2`.

**Transpose graph:** reverse every edge → `transpose[1]=[0]`, `transpose[2]=[1]`, `transpose[3]=[1]`, `transpose[0]=[2]`, `transpose[4]=[3]`.

**Pass 2 — DFS on transpose, popping `st` in order `0, 1, 3, 4, 2`:**

| Pop | Already visited? | Action | SCC discovered |
|---|---|---|---|
| `0` | no | `count = 1`; DFS on transpose from `0`: `0 → 2` (transpose[0]) → `2 → 1` (transpose[2]) → `1 → 0` (already visited, stop) | `{0, 2, 1}` |
| `1` | **yes** (just visited above) | skip | — |
| `3` | no | `count = 2`; DFS on transpose from `3`: `transpose[3] = [1]`, already visited, nothing new | `{3}` |
| `4` | no | `count = 3`; DFS on transpose from `4`: `transpose[4] = [3]`, already visited, nothing new | `{4}` |
| `2` | **yes** | skip | — |

Final `count = 3` — matching the graph's actual structure: the 3-cycle `{0, 1, 2}` forms one SCC (fully mutually reachable), while `3` and `4` are each their own singleton SCC (there's a path `1 → 3 → 4` but no way back, so they can't be mutually reachable with anything).

## Complexity

- Time: O(V + E) — two full DFS passes (original graph, then transpose), each O(V + E), plus O(V + E) to build the transpose
- Space: O(V + E) for `adj` and `transpose`, plus O(V) for `vis`, `st`, and recursion stack depth
