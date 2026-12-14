# Floyd-Warshall Algorithm (All-Pairs Shortest Path)

## Problem

Given a directed graph as a `dist` adjacency matrix (`dist[i][j]` = weight of edge `i → j`, `1e8` if no direct edge, `dist[i][i] = 0`), compute the **shortest distance between every pair of vertices**, updating `dist` in place.

Examples:

```text
dist = [[0, 3, 1e8],
        [1e8, 0, 1],
        [1e8, 1e8, 0]]
→ dist becomes [[0, 3, 4],
                [1e8, 0, 1],
                [1e8, 1e8, 0]]   (path 0→1→2 gives dist[0][2] = 3+1 = 4)
```

---

## Intuition

Unlike Dijkstra or Bellman-Ford, which find shortest paths from a **single source**, Floyd-Warshall solves the **all-pairs shortest path** problem directly by reasoning about intermediate vertices rather than a starting vertex: "is the path from `i` to `j` shorter if it's allowed to pass through vertex `via`?" By progressively allowing more vertices to be used as intermediates (`via = 0, 1, ..., V-1`), every pair's shortest distance using *any* subset of intermediates gets computed. As a side effect, it also detects **negative weight cycles**: if a vertex's shortest "distance to itself" (`dist[i][i]`) ever drops below `0`, some cycle through `i` has negative total weight.

---

## Approach

**`floydWarshall(dist)`:**

1. `V = dist.size()`.
2. Loop `via` from `0` to `V-1` — this must be the **outermost** loop. At the start of iteration `via`, `dist[i][j]` already holds the shortest `i→j` distance using only vertices `{0, ..., via-1}` as intermediates; the loop body extends that to also allow `via` itself.
3. For every pair `(i, j)`, check if routing through `via` improves the distance: if both `dist[i][via]` and `dist[via][j]` are reachable (not the `1e8` sentinel), then `dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j])`.
4. After all `V` iterations, `dist[i][j]` is the true shortest distance between every pair (or `1e8` if unreachable).

The `1e8` sentinel (rather than `INT_MAX`) is deliberate: it keeps `dist[i][via] + dist[via][j]` from overflowing even when both operands are near the sentinel value, while still being guarded against by the reachability check before any addition happens.

---

## Code

```cpp
class Solution {
  public:
    void floydWarshall(vector<vector<int>> &dist) {
        // different from dijkstra and bellman-ford, as this is not a single source shortest path algorithm,
        // but an all pair shortest path algorithm
        // it is a multi source shortest path algo, also helps find negative weight cycles in the graph

        // dist is assumed to already be the adjacency matrix: dist[i][j] = edge weight (or 1e8 as "infinity"
        // sentinel if no direct edge), and dist[i][i] = 0 for every vertex. This function updates it in place
        // to become the all-pairs shortest distance matrix.

        // try going through all the vertices and check if the distance from i to j can be minimized by going through k
        int V = dist.size();

        // via must be the OUTERMOST loop: dist[i][via] and dist[via][j] used inside iteration `via` must
        // already reflect the best paths using only vertices {0..via-1} as intermediates, which only holds
        // if we finish relaxing through each `via` completely before moving to the next one.
        for(int via = 0; via < V; via++) {

            for(int i = 0; i < V; i++) {

                for(int j = 0; j < V; j++) {

                    // 1e8 is the "unreachable" sentinel; only relax i->j through `via` if both the i->via
                    // and via->j legs are already reachable, otherwise the sum would be a meaningless
                    // (and potentially overflowing) "infinity + infinity" value.
                    if(dist[i][via] != 1e8 && dist[via][j] != 1e8) {
                        dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j]);
                    }

                }

            }

        }

        // After all V iterations, dist[i][j] holds the shortest distance from i to j using any vertices as
        // intermediates. If the graph has a negative weight cycle, dist[i][i] will end up negative for some
        // vertex i on that cycle (see negative_cycle_floyd_warhsall.cpp for that check).
    }
};
```

---

## Example

Consider `V = 3`, initial `dist`:

```text
       0     1     2
  0 [  0     3   1e8 ]
  1 [ 1e8    0     1 ]
  2 [ 1e8   1e8    0 ]
```

```text
via=0: no i has a finite dist[i][0] except dist[0][0]=0, and dist[0][j] doesn't improve via itself → no change

via=1: dist[i][1] finite for i=0 (dist[0][1]=3)
  i=0, j=2: dist[0][1]=3, dist[1][2]=1 → dist[0][2] = min(1e8, 3+1) = 4

via=2: dist[i][2] finite for i=0 (4), i=1 (1)
  no j has dist[2][j] finite besides dist[2][2]=0 → no further improvement
```

Final `dist`:

```text
       0     1    2
  0 [  0     3    4 ]
  1 [ 1e8    0    1 ]
  2 [ 1e8   1e8   0 ]
```

`dist[0][2] = 4` (via `0 → 1 → 2`), matching the direct sum `3 + 1`.

---

## Complexity

- **Time:** `O(V^3)` — three nested loops over all vertices.
- **Space:** `O(1)` extra (updates `dist` in place); `O(V^2)` if counting the input matrix itself.

---

## Pattern to Remember

```text
for via in [0, V):        // MUST be outermost
  for i in [0, V):
    for j in [0, V):
      if reachable(i, via) and reachable(via, j):
        dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j])

dist[i][i] < 0 after running  ⇒  negative weight cycle through i
```

### Key Idea

> **Instead of growing shortest paths outward from a single source, Floyd-Warshall grows the *set of allowed intermediate vertices* — after considering vertex `via`, every pair's distance is optimal over all paths that only use vertices `0..via` as waypoints, so by the end all `V` vertices have been allowed and every pair is truly optimal.**
