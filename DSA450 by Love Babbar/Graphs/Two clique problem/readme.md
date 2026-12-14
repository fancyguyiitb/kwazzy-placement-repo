# Two Clique Problem

## Problem

Given an undirected graph with `V` vertices and `edges`, determine whether its vertices can be **split into two cliques** — two groups such that within each group, every pair of vertices is directly connected by an edge (edges *between* the two groups are irrelevant/allowed to be absent).

Examples:

```text
V = 4, edges = [[0,1],[2,3]] → true   ({0,1} and {2,3} are each a clique — trivially, since a single edge is a 2-clique)
V = 3, edges = [[0,1]]        → true   ({0,1} clique, {2} a trivial 1-vertex clique)
```

---

## Intuition

This relies on a classic graph-theory fact: a graph can be partitioned into **two cliques** if and only if its **complement graph is bipartite**. Why: if `V` splits into cliques `A` and `B`, then every pair *within* `A` and every pair *within* `B` has an edge in the original graph — meaning those pairs have **no** edge in the complement graph. So in the complement, all "missing" edges are exactly the within-group pairs, and the only edges that *can* exist in the complement are pairs that cross between `A` and `B` — which is precisely the definition of a bipartite graph with parts `A` and `B`.

So: build the complement graph, then check if it's bipartite (2-colorable) using the same backtracking approach as the [M Coloring Problem](../M%20coloring%20problem/readme.md) with `m` fixed to `2`.

---

## Approach

**`canBeDivided(V, edges)`:**

1. Build the **complement edge list**: for every pair `(i, j)` with `i < j`, if neither `[i,j]` nor `[j,i]` appears in the original `edges`, then `(i, j)` is an edge in the complement graph. Only scanning `j > i` (not every ordered pair) visits each unordered pair exactly once, avoiding duplicate complement edges.
2. Return `isBipartite(V, complementEdges)`.

**`isBipartite(V, edges)`:** builds an adjacency list from `edges`, then delegates to the same backtracking coloring search as the M Coloring Problem, fixed at `m = 2`: a graph is bipartite exactly when it can be validly 2-colored (no edge connects two same-colored vertices).

**`solveRec(node, adj, V, m, color)`** and **`isSafe(node, adj, color, col)`** are the identical M-coloring backtracking routines: try each color `1..m` for `node`, recurse to `node+1` if safe, backtrack (`color[node] = 0`) otherwise.

---

## Code

```cpp
class Solution {
  public:
    bool canBeDivided(int V, vector<vector<int>> &edges) {
        //A Clique is a subgraph of graph such that all vertices in subgraph are completely connected with each other. A graph can be divided in two cliques if its complement graph is Bipartitite

        // create the complement graph as a list of EDGE PAIRS (not an adjacency list), since that's
        // what isBipartite expects (it does edge[0]/edge[1] on each entry). Only scanning j > i (not
        // every ordered pair) avoids discovering — and pushing — the same complement edge twice.
        vector<vector<int>> complementEdges;
        for(int i = 0; i < V; i++) {
            for(int j = i + 1; j < V; j++) {
                if(find(edges.begin(), edges.end(), vector<int>{i, j}) == edges.end() && find(edges.begin(), edges.end(), vector<int>{j, i}) == edges.end()) {
                    complementEdges.push_back({i, j});
                }
            }
        }

        return isBipartite(V, complementEdges);
    }

    // A graph is bipartite iff it's 2-colorable (no edge connects two same-colored vertices), so
    // this reuses the exact same backtracking as the M Coloring Problem with m fixed to 2.
    bool isBipartite(int V, vector<vector<int>> &edges) {
        // create adj list
        vector<vector<int>> adj(V);
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> color(V, 0);
        return solveRec(0, adj, V, 2, color);
    }

    bool solveRec(int node, vector<vector<int>> &adj, int V, int m, vector<int> &color) {
        if(node == V) {
            return true;
        }

        for(int col = 1; col <= m; col++) {
            if(isSafe(node, adj, color, col)) {
                // color the node
                color[node] = col;

                // recursive call
                if(solveRec(node + 1, adj, V, m, color))
                    return true;

                // backtrack
                color[node] = 0;
            }
        }

        return false;
    }


    bool isSafe(int node, vector<vector<int>> &adj, vector<int> &color, int col) {
        for(auto nbr : adj[node]) {
            if(color[nbr] == col) {
                return false;
            }
        }
        return true;
    }
};
```

---

## Example

Consider `V = 4`, `edges = [[0,1],[2,3]]` (two disjoint edges — expect `true`, since `{0,1}` and `{2,3}` are each a 2-clique):

```text
Building complementEdges (skip pairs that are already edges):
  i=0,j=1: [0,1] is an edge -> skip
  i=0,j=2: not an edge -> add [0,2]
  i=0,j=3: not an edge -> add [0,3]
  i=1,j=2: not an edge -> add [1,2]
  i=1,j=3: not an edge -> add [1,3]
  i=2,j=3: [2,3] is an edge -> skip

complementEdges = [[0,2],[0,3],[1,2],[1,3]]   (this is K(2,2): parts {0,1} and {2,3})

isBipartite(4, complementEdges):
  adj[0]=[2,3], adj[1]=[2,3], adj[2]=[0,1], adj[3]=[0,1]
  solveRec(0,...): color[0]=1 (safe, no neighbors colored yet)
    solveRec(1,...): color[1]=1 (safe, adj[1]'s neighbors {2,3} uncolored)
      solveRec(2,...): col=1 unsafe (adj[2]={0,1} both color 1) -> col=2 safe -> color[2]=2
        solveRec(3,...): col=1 unsafe (adj[3]={0,1} both color 1) -> col=2 safe -> color[3]=2
          solveRec(4,...) -> node==V -> true
```

`isBipartite` returns **true**, so `canBeDivided` returns **true** — the complement graph's 2-coloring `{0,1}` (color 1) / `{2,3}` (color 2) is exactly the two-clique split of the original graph.

---

## Complexity

- **Time:** `O(V^2 · E)` for building the complement edge list (`O(V^2)` pairs, each doing an `O(E)` linear `find`), plus `O(2^V)` worst case for the backtracking bipartite check (though in practice it terminates quickly since a `false` in `isSafe` prunes immediately).
- **Space:** `O(V^2)` for the complement edge list in the worst case, plus `O(V)` for `color` and recursion depth.

---

## Pattern to Remember

```text
graph splits into 2 cliques  <=>  complement(graph) is bipartite  <=>  complement(graph) is 2-colorable

complement(graph): edge (i,j) exists in complement iff (i,j) is NOT an edge in the original graph
```

### Key Idea

> **"Partition into two mutually-exclusive-and-fully-connected groups" and "2-color so no edge shares a color" are complementary problems — literally, via the graph complement — so an unfamiliar-looking clique-partition question reduces directly to a bipartiteness check once you flip every present/absent edge.**
