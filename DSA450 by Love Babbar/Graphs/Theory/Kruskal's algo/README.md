# Kruskal's Algorithm (Minimum Spanning Tree)

Finds the total weight of a Minimum Spanning Tree (MST) of a weighted, undirected, connected graph, using Kruskal's greedy edge-sorting approach backed by a Disjoint Set Union (Union-Find) structure with union by rank and path compression.

## Class: `Solution`

| Member | Description |
|---|---|
| `int kruskalsMST(int V, vector<vector<int>> &edges)` | Sorts all edges by weight, then greedily adds each edge (in increasing weight order) to the MST if its two endpoints are currently in different components, tracked via Union-Find. Returns the total MST weight. |
| `void makeSet(vector<int> &parent, vector<int> &rank, int n)` | Initializes each of the `n` nodes as its own component: `parent[i] = i`. |
| `int findParent(int node, vector<int>& parent)` | Finds the representative (root) of `node`'s component, applying **path compression**: every node visited along the way gets its `parent` pointer rewritten directly to the root, flattening the tree for future lookups. |
| `void unionSet(int u, int v, vector<int> &parent, vector<int> &rank)` | Merges the components containing `u` and `v`, applying **union by rank**: the component with the smaller rank (tree height estimate) is attached under the one with the larger rank, to keep trees shallow. |
| `static bool Compare(vector<int> &a, vector<int> &b)` | Comparator used to sort `edges` by weight (`a[2] < b[2]`), ascending. |

## Intuition

Kruskal's algorithm builds the MST by being as greedy as possible about weight: always consider the globally cheapest remaining edge next, and take it **unless** it would create a cycle (i.e. unless its two endpoints are already connected through previously-chosen edges). Because an MST is, by definition, the cheapest set of edges that connects every vertex without any cycles, and because taking the cheapest available edge that doesn't create a cycle can never be a wrong choice for reaching that goal (this is the cut property / exchange argument that makes the greedy choice safe), sorting edges once and scanning them in weight order is sufficient — no backtracking is ever needed.

The only question left is "are these two endpoints already connected?", and answering that efficiently (rather than re-running a graph traversal per edge) is exactly what a Disjoint Set Union structure is for:
- **`findParent`** answers "which component is this node in?" by walking up to the root, and along the way rewires every visited node to point straight at the root (**path compression**) — so the *next* query for any of those nodes is O(1)-ish instead of re-walking the same chain.
- **`unionSet`** merges two components by making one root point to the other, and always attaches the *shorter* tree under the *taller* one (**union by rank**) — this keeps the overall tree height logarithmic, rather than letting long chains build up if merges always went one particular direction.

Together, path compression and union by rank give near-constant-time (inverse-Ackermann, effectively O(1) in practice) `find`/`union` operations, which is what keeps Kruskal's algorithm at O(E log E) overall — dominated by the initial sort, not by the Union-Find work.

## How it works

1. `makeSet` initializes every node as its own singleton component.
2. `sort(edges.begin(), edges.end(), Compare)` sorts all edges by weight, ascending.
3. Scan the sorted edges in order. For each edge `(u, v, wt)`:
   - Find the root of `u`'s component and the root of `v`'s component via `findParent` (which also path-compresses both lookups).
   - If the roots differ, `u` and `v` are in different components — adding this edge cannot create a cycle, so add its weight to `minWeight` and merge the two components with `unionSet`.
   - If the roots are equal, `u` and `v` are already connected — adding this edge would create a cycle, so skip it.
4. Return `minWeight`, the total weight of the MST.

## Dry run

Edges: `[[0,1,10],[0,2,6],[0,3,5],[1,3,15],[2,3,4]]`, `V = 4`

Sorted by weight: `(2,3,4)`, `(0,3,5)`, `(0,2,6)`, `(0,1,10)`, `(1,3,15)`

Initial: `parent = [0,1,2,3]`, `rank = [0,0,0,0]`, `minWeight = 0`

| Edge `(u,v,wt)` | `find(u)` | `find(v)` | Same component? | Action | `minWeight` | `parent` after |
|---|---|---|---|---|---|---|
| `(2,3,4)` | 2 | 3 | no | union(2,3): equal rank → `parent[3]=2`, `rank[2]++` | 4 | `[0,1,2,2]`, `rank=[0,0,1,0]` |
| `(0,3,5)` | 0 | 2 (path-compressed: `find(3)` follows `3→2`, root `2`) | no | union(0,2): `rank[0]=0 < rank[2]=1` → `parent[0]=2` | 9 | `[2,1,2,2]` |
| `(0,2,6)` | 2 (`find(0)`: `0→2`, root `2`) | 2 | **yes** | skip (would form a cycle) | 9 | unchanged |
| `(0,1,10)` | 2 | 1 | no | union(2,1): `rank[2]=1 > rank[1]=0` → `parent[1]=2` | 19 | `[2,2,2,2]` |
| `(1,3,15)` | 2 (`find(1)`: `1→2`, root) | 2 (`find(3)`: already `2`) | **yes** | skip (would form a cycle) | 19 | unchanged |

All 4 nodes end up in one component (`parent = [2,2,2,2]`), confirming a spanning tree was built using exactly `V-1 = 3` edges (`2-3`, `0-3`... conceptually `0-2`, `1-2`), for a total MST weight of **19**.

## Complexity

- Time: O(E log E) for sorting the edges (dominates), plus O(E · α(V)) for the Union-Find operations, where `α` is the inverse Ackermann function (effectively constant)
- Space: O(V) for `parent` and `rank`
