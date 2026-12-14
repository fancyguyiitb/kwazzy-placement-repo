# Detect Negative Weight Cycle (Floyd-Warshall)

## Problem

Given `V` vertices and a list of directed, weighted `edges` (`edges[i] = [u, v, wt]`), determine whether the graph contains a **negative weight cycle**.

Examples:

```text
V = 3, edges = [[0,1,1],[1,2,-1],[2,0,-1]]  → true   (cycle 0→1→2→0 has weight 1-1-1 = -1)
V = 3, edges = [[0,1,1],[1,2,2],[2,0,3]]    → false  (cycle weight 1+2+3 = 6, not negative)
```

---

## Intuition

Floyd-Warshall (see [readme.md](readme.md)) computes the shortest distance between every pair of vertices, including `dist[i][i]` — the shortest way to leave `i` and come back to `i`. Normally that's `0` (stay put). But if some cycle through `i` has a net **negative** total weight, "going around" it becomes cheaper than "not moving at all," and the algorithm's relaxation step will pull `dist[i][i]` below `0`. So: run Floyd-Warshall, then just scan the diagonal — a negative entry anywhere means a negative cycle exists somewhere in the graph.

---

## Approach

**`detectNegCycle(V, edges)`:**

1. Build the adjacency list from the directed edges, then convert it into a `dist` matrix: `dist[i][i] = 0` for every vertex, `dist[i][v] = wt` for every edge `i → v`. Use `min` (not a plain overwrite) when seeding `dist[i][v]`, so that parallel edges between the same pair of vertices don't let a more expensive duplicate clobber a cheaper one.
2. Run the standard Floyd-Warshall relaxation (see [readme.md](readme.md) for the full derivation): for every `via`, `i`, `j`, if both legs `i→via` and `via→j` are reachable, `dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j])`.
3. After relaxation, scan the diagonal: if any `dist[i][i] < 0`, a negative cycle passes through vertex `i` — return `true`. Otherwise return `false`.

A finite sentinel (`1e8`) is used for "unreachable" instead of `INT_MAX`, since summing two `INT_MAX`-ish values during relaxation would silently overflow (undefined behavior for signed `int`), while `1e8 + 1e8` stays safely within `int` range.

---

## Code

```cpp
class Solution {
    public: 
        bool detectNegCycle(int V, vector<vector<int>> &edges) {
            // Use a bounded sentinel (not INT_MAX) for "infinity": INT_MAX + INT_MAX in the relaxation step
            // below would be signed integer overflow (undefined behavior), whereas 1e8 + 1e8 safely fits
            // in an int. This mirrors the sentinel used in floyd_wasrhall_algo.cpp.
            const int INF = 1e8;

            // create a distance array and initialize it with infinity
            vector<vector<int>> dist(V, vector<int>(V, INF));

           // create adj list (edges are directed: u -> v with weight wt)
           vector<vector<pair<int, int>>> adj(V);
           for(auto it: edges) {
               int u = it[0];
               int v = it[1];
               int wt = it[2];

               adj[u].push_back({v, wt});
           }

           // convert adj list to distance matrix
           for(int i = 0; i < V; i++) {
               dist[i][i] = 0;
               for(auto it: adj[i]) {
                   int v = it.first;
                   int wt = it.second;

                   // Take the min, not a plain overwrite: if the input has parallel edges between the same
                   // pair of vertices, only the cheapest one should seed the distance matrix, otherwise a
                   // later (more expensive) duplicate edge would incorrectly clobber a cheaper one.
                   dist[i][v] = min(dist[i][v], wt);
               }
           }

            // floyd warshall algo
            for(int via = 0; via < V; via++) {
                for(int i = 0; i < V; i++) {
                    for(int j = 0; j < V; j++) {
                        // only relax through `via` if both legs are already reachable, otherwise we'd be
                        // adding two "infinity" sentinels together
                        if(dist[i][via] != INF && dist[via][j] != INF) {
                            dist[i][j] = min(dist[i][j], dist[i][via] + dist[via][j]);
                        }
                    }
                }
            }

            // check for negative cycle: after running Floyd-Warshall, a vertex can only have dist[i][i] < 0
            // if some path leaves i and comes back to i with a net negative weight, i.e. a negative cycle
            // through i
            for(int i = 0; i < V; i++) {
                if(dist[i][i] < 0) {
                    return true;
                }
            }
            return false;
        }
};
```

---

## Example

Consider `V = 3`, `edges = [[0,1,1],[1,2,-1],[2,0,-1]]` (a cycle `0→1→2→0` with total weight `1 + (-1) + (-1) = -1`):

```text
Initial dist:
       0     1     2
  0 [  0     1   INF ]
  1 [ INF    0    -1 ]
  2 [ -1    INF    0 ]

via=0: i=2,j=1: dist[2][0]=-1, dist[0][1]=1 → dist[2][1] = min(INF, -1+1) = 0

via=1: i=0,j=2: dist[0][1]=1, dist[1][2]=-1 → dist[0][2] = min(INF, 1-1) = 0
       i=2,j=2: dist[2][1]=0, dist[1][2]=-1 → dist[2][2] = min(0, 0-1) = -1   ← negative!

via=2: i=0,j=0: dist[0][2]=0, dist[2][0]=-1 → dist[0][0] = min(0, 0-1) = -1   ← negative!
       i=1,j=1: dist[1][2]=-1, dist[2][1]=0 → dist[1][1] = min(0, -1+0) = -1  ← negative!
```

Final diagonal: `dist[0][0] = -1`, `dist[1][1] = -1`, `dist[2][2] = -1` — all negative, so `detectNegCycle` returns **true**.

---

## Complexity

- **Time:** `O(V^3)` — dominated by the Floyd-Warshall relaxation, same as the base algorithm.
- **Space:** `O(V^2)` for the `dist` matrix and adjacency list.

---

## Pattern to Remember

```text
run Floyd-Warshall to fill dist[][]
if dist[i][i] < 0 for any i → negative weight cycle exists (through vertex i)
```

### Key Idea

> **The diagonal of the all-pairs shortest-distance matrix is normally all zeros — "the shortest way from a vertex back to itself is to not move." A negative entry there is only possible if some cycle through that vertex is a net win to traverse, which is exactly the definition of a negative weight cycle.**
