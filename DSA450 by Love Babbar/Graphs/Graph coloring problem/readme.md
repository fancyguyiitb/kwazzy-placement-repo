# Graph Coloring Problem (Minimum Colors)

## Problem

Given an undirected graph with `V` vertices and its `edges`, find the **minimum number of colors** needed so that no two adjacent vertices share the same color (the graph's **chromatic number**).

Examples:

```text
V = 4, edges = [[0,1],[1,2],[2,3],[3,0],[0,2]] → 3
V = 3, edges = [[0,1],[1,2],[0,2]] (triangle)  → 3
V = 2, edges = [[0,1]]                          → 2
```

---

## Intuition

This builds directly on the [M Coloring Problem](../M%20coloring%20problem/readme.md): "can this graph be colored with **at most `m`** colors?" is a yes/no backtracking check. The **minimum** number of colors is just the smallest `m` for which that check succeeds — so try `m = 1, 2, 3, ...` in increasing order and stop at the first `m` that works. Since every graph with `V` vertices is trivially colorable by giving each vertex its own unique color, `m` never needs to exceed `V`.

---

## Approach

**`graphColoring(V, edges)`:**

1. Build the adjacency list from the (undirected) edges.
2. Initialize `color[i] = 0` for every vertex (`0` = uncolored).
3. Try `m` from `1` up to `V`: for each `m`, run the same backtracking search as the M Coloring Problem (`solveRec(0, adj, color, V, m)`). The **first** `m` for which it returns `true` is the chromatic number — return it immediately.
4. `return V` is an unreachable fallback (coloring with `m = V` colors — one per vertex — always succeeds, so the loop always returns before falling through).

**`solveRec(node, adj, color, V, m)`** and **`isSafe(currNode, adj, color, col)`** are identical to the M Coloring Problem: assign a safe color to `node`, recurse to `node + 1`, and backtrack (`color[node] = 0`) if that path doesn't lead to a complete valid coloring.

Note that when `solveRec` returns `false` for a given `m`, every tentative assignment made during that attempt has already been undone via backtracking, so `color` is back to all zeros before the next (larger) `m` is tried.

---

## Code

```cpp
class Solution {
public:
    // we can use the m coloring problem to find the minimum number of colors required to color a graph
    // such that no two adjacent vertices have the same color. The function graphColoring takes the number
    // of vertices V and a list of edges as input and returns the minimum number of colors needed.
    int graphColoring(int V, vector<vector<int>>& edges) {

        vector<vector<int>> adj(V);

        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> color(V, 0);

        for (int m = 1; m <= V; m++) { // max possible colors can be equal to number of vertices in the graph

            if (solveRec(0, adj, color, V, m))
                return m;
        }

        return V;
    }

    bool solveRec(int node,
                  vector<vector<int>>& adj,
                  vector<int>& color,
                  int V,
                  int m) {

        if (node == V)
            return true;

        for (int col = 1; col <= m; col++) {

            if (isSafe(node, adj, color, col)) {

                color[node] = col;

                if (solveRec(node + 1, adj, color, V, m))
                    return true;

                color[node] = 0; // backtrack
            }
        }

        return false;
    }

    bool isSafe(int currNode,
                vector<vector<int>>& adj,
                vector<int>& color,
                int col) {

        for (int neighbor : adj[currNode]) {

            if (color[neighbor] == col)
                return false;
        }

        return true;
    }
};
```

---

## Example

Consider a triangle `V = 3`, `edges = [[0,1],[1,2],[0,2]]`:

```text
m=1: solveRec(0, ..., m=1)
  node=0: col=1 safe → color[0]=1
    node=1: col=1 → isSafe? adj[1]=[0,2], color[0]=1 → conflict → no colors left (m=1) → false
  backtrack color[0]=0 → solveRec returns false → m=1 fails

m=2: solveRec(0, ..., m=2)
  (same as the M Coloring Problem's worked example for m=2) → fails, color reset to all 0

m=3: solveRec(0, ..., m=3)
  node=0: color[0]=1
    node=1: col=1 conflict, col=2 safe → color[1]=2
      node=2: col=1 conflict (adj to 0), col=2 conflict (adj to 1), col=3 safe → color[2]=3
        node==V=3 → true
      → propagates true all the way up

graphColoring returns 3
```

Matches the known chromatic number of a triangle: **3**.

---

## Complexity

- **Time:** `O(V · m^V)` worst case — the M-coloring backtracking check (`O(m^V)`) is repeated for every candidate `m` from `1` to `V`.
- **Space:** `O(V)` for the `color` array and recursion stack, plus `O(V + edges)` for the adjacency list.

---

## Pattern to Remember

```text
for m in [1, V]:
  if MColoring(V, edges, m) is possible:   // same backtracking as the M Coloring Problem
    return m                               // first m that works = chromatic number
return V                                    // unreachable fallback; m=V always succeeds
```

### Key Idea

> **Minimum-colors is just "binary search in spirit, but linear in practice" over the M Coloring Problem's yes/no check — since feasibility is monotonic in `m` (if `m` colors suffice, so does any larger `m`), the first `m` that succeeds is exactly the chromatic number.**
