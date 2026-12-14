# M Coloring Problem

## Problem

Given an undirected graph with `v` vertices and its `edges`, and an integer `m`, determine whether the graph's vertices can be colored using **at most `m` colors** such that **no two adjacent vertices share the same color**.

Examples:

```text
v = 4, edges = [[0,1],[1,2],[2,3],[3,0],[0,2]], m = 3 → true
v = 3, edges = [[0,1],[1,2],[0,2]] (triangle),   m = 2 → false   (a triangle needs 3 colors)
```

---

## Intuition

This is a classic **backtracking** problem: try coloring vertices one at a time, and whenever a color choice would conflict with an already-colored neighbor, undo it and try the next color. If every color for the current vertex leads to a dead end, backtrack to the previous vertex and try its next option. Since vertices are processed in a fixed order `0, 1, ..., v-1`, checking "is this color safe for this vertex" only needs to look at the neighbors that were already colored (any not-yet-colored neighbor is still `0`, i.e. uncolored, so it can never falsely block a color).

---

## Approach

**`graphColoring(v, edges, m)`:**

1. Build the adjacency list from the (undirected) edges.
2. Initialize `color[i] = 0` for every vertex (`0` means "uncolored"; valid colors are `1..m`).
3. Kick off the backtracking search from vertex `0`: `solveRec(0, adj, color, m, v)`.

**`solveRec(node, adj, color, m, v)`:**

1. Base case: `node == v` — every vertex has been successfully colored, so return `true`.
2. Try every color `col` from `1` to `m`:
   - If `isSafe(node, adj, color, col)` (no already-colored neighbor uses `col`), tentatively set `color[node] = col`.
   - Recurse on the next vertex: `solveRec(node + 1, ...)`. If it succeeds, propagate `true` up immediately.
   - Otherwise, **backtrack**: reset `color[node] = 0` and try the next color.
3. If no color from `1` to `m` leads to a full valid coloring, return `false`.

**`isSafe(currNode, adj, color, col)`:**

Check every neighbor of `currNode`; if any neighbor already has color `col`, `col` isn't safe for `currNode` — return `false`. Otherwise `true`.

---

## Code

```cpp
class Solution {
  public:
    // determine if given undirected graph can be colored using max m colors so no adjacent vertices of graph are colored with same color
    bool graphColoring(int v, vector<vector<int>> &edges, int m) {
        vector<vector<int>> adj(v);
        for(auto edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        vector<int> color(v, 0);
        return solveRec(0, adj, color, m, v);
    }

    bool solveRec(int node, vector<vector<int>> &adj, vector<int> &color, int m, int v) {
        if(node == v) 
            return true;

        for(int col = 1; col <= m; col++) {
            if(isSafe(node, adj, color, col)) {
                color[node] = col;
                if(solveRec(node + 1, adj, color, m, v)) 
                    return true;
                color[node] = 0;
            }
        }
        return false;
    }

    bool isSafe(int currNode, vector<vector<int>> &adj, vector<int> &color, int col) {
        for(auto it : adj[currNode]) {
            if(color[it] == col) 
                return false; //any adjacent node should not have same color as current node
        }
        return true;
    }
};
```

---

## Example

Consider a triangle `v = 3`, `edges = [[0,1],[1,2],[0,2]]`, `m = 2`:

```text
node=0: try col=1 → isSafe(0, col=1) = true (no colored neighbors yet) → color[0]=1
  node=1: try col=1 → isSafe(1, col=1)? adj[1]=[0,2], color[0]=1 → conflict → false
          try col=2 → isSafe(1, col=2)? no neighbor has color 2 → true → color[1]=2
    node=2: try col=1 → isSafe(2, col=1)? adj[2]=[1,0], color[0]=1 → conflict → false
            try col=2 → isSafe(2, col=2)? adj[2]=[1,0], color[1]=2 → conflict → false
            no valid color for node=2 → return false
    backtrack: color[1]=0
  no more colors to try for node=1 → return false
backtrack: color[0]=0
try col=2 for node=0 → symmetric to above → also fails

no color for node=0 leads to a solution → graphColoring returns false
```

Matches the known fact that a triangle (3 mutually adjacent vertices) needs at least 3 colors.

---

## Complexity

- **Time:** `O(m^v)` worst case — at each of the `v` vertices, up to `m` colors are tried, and `isSafe` costs `O(degree)`; the backtracking prunes many branches early in practice but the theoretical worst case is exponential.
- **Space:** `O(v)` for the `color` array and recursion stack, plus `O(v + edges)` for the adjacency list.

---

## Pattern to Remember

```text
solveRec(node): try color[node] = 1..m
  if isSafe(node, col): tentatively assign, recurse to node+1
    if recursion succeeds → propagate true
    else → undo (color[node] = 0) and try next color
  node == v → all vertices colored successfully → true
  no color works → false (triggers backtrack in caller)
```

### Key Idea

> **Graph coloring is "assign, recurse, undo if it doesn't pan out" — the backtracking only needs to check already-colored neighbors, since an uncolored neighbor can never conflict, which is what makes `isSafe` a simple linear scan.**
