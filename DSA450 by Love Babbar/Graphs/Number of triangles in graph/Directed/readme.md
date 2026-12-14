# Number of Triangles in a Directed Graph

## Problem

Given `n` vertices and a list of directed `edges`, count the number of **directed triangles** — 3-vertex cycles `i → j → k → i` where every edge points the same way around the cycle.

Examples:

```text
n = 3, edges = [[1,2],[2,3],[3,1]] → 1   (a single directed 3-cycle 1->2->3->1)
n = 3, edges = [[1,2],[2,3],[1,3]] → 0   (no edge points back from 3 to 1 or 2, so no closed cycle)
```

This is the directed counterpart of [Number of Triangles in an Undirected Graph](../Undirected/readme.md) — same core traversal, but edges are one-directional, so a triangle only counts if all three edges align around the same rotational direction.

---

## Intuition

Same core idea as the undirected version: walk every 2-edge path `i → j → k` and check whether a 3rd edge `k → i` closes it into a cycle. Since edges are directed, this only finds genuine directed 3-cycles — there's no "either direction" ambiguity to worry about, since `i → j → k → i` and `i → k → j → i` are two structurally different cycles requiring different edges to exist (not just a re-traversal of the same triangle).

---

## Approach

1. **Build the adjacency list**, one direction only (`u → v` from each `edges[i] = [u, v]`).
2. **Triple nested loop**: for every vertex `i`, for every outgoing neighbor `j` of `i`, for every outgoing neighbor `k` of `j`, check whether `i` appears in `adj[k]` (i.e. `k → i` exists). If so, `i → j → k → i` is a closed directed cycle — increment `triangleCount`.
3. **Divide by 3**: for a genuine directed 3-cycle involving vertices `{a,b,c}` (with edges going one consistent way around), this loop discovers it exactly once per vertex used as the "starting" `i` — 3 vertices in the cycle means the raw count is exactly `3x` the true number of distinct cycles.

---

## Code

```cpp
class Solution {
  public:
    int countTriangles(int n, vector<vector<int>> &edges) {
        //create adjacency list
        vector<vector<int>> adj(n + 1);
        for(auto &edge : edges) {
            int u = edge[0], v = edge[1];
            adj[u].push_back(v);
        }

        //count triangles
        // looks specifically for directed 3-cycles: i -> j -> k -> i. Each such cycle is found
        // exactly once per vertex used as the "starting" i (3 vertices in the cycle => counted 3
        // times), since edges only go one way, unlike the undirected version's 6x overcount.
        int triangleCount = 0;
        for(int i = 1; i <= n; i++) {
            for(int j : adj[i]) {
                for(int k : adj[j]) {
                    if(find(adj[k].begin(), adj[k].end(), i) != adj[k].end()) {
                        triangleCount++;
                    }
                }
            }
        }

        return triangleCount / 3; //each triangle is counted 3 times
    }
};
```

---

## Example

Consider `n = 3`, `edges = [[1,2],[2,3],[3,1]]` (a directed cycle `1 → 2 → 3 → 1`):

```text
adj[1] = [2], adj[2] = [3], adj[3] = [1]

i=1: j=2: k=3 -> adj[3] has 1? yes -> count++
i=1 contributes 1

i=2: j=3: k=1 -> adj[1] has 2? yes -> count++
i=2 contributes 1

i=3: j=1: k=2 -> adj[2] has 3? yes -> count++
i=3 contributes 1

triangleCount = 3, 3 / 3 = 1
```

`countTriangles` returns **1** — the single directed cycle `1 → 2 → 3 → 1`.

Contrast with `edges = [[1,2],[2,3],[1,3]]` (no edge points back into the "start" of any 2-path): every `find(adj[k], i)` check fails, `triangleCount` stays `0`, and the result is `0` — even though `{1,2,3}` would be a triangle in the *undirected* sense.

---

## Complexity

- **Time:** `O(V · d^3)` worst case (three nested traversals plus a linear `find` per check) — same shape as the undirected version; an `unordered_set`-based adjacency structure would speed up the innermost lookup to `O(1)`.
- **Space:** `O(V + E)` for the adjacency list.

---

## Pattern to Remember

```text
for i in vertices:
  for j in adj[i]:
    for k in adj[j]:
      if i in adj[k]: triangleCount++     // i->j->k->i closes a directed cycle
return triangleCount / 3                   // exactly 1 count per vertex in the cycle used as start
```

### Key Idea

> **Directionality removes the "which way around" ambiguity that inflates the undirected count — a directed 3-cycle can only be traversed one way, so each cycle is found exactly once per starting vertex (divide by 3), instead of once per (vertex, direction) pair (divide by 6).**
