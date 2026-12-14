# Check if a Given Graph is a Tree

## Problem

Given an undirected graph with `n` nodes and `m` edges, determine whether it forms a valid tree (connected and acyclic).

Example:

```text
n=5, edges=[[0,1],[0,2],[0,3],[1,4]]
→ true   (4 edges = n-1, connected, no cycle)

n=5, edges=[[0,1],[1,2],[2,3],[3,4],[4,0]]
→ false  (5 edges = n, forms a cycle)
```

---

## Intuition

A graph with `n` nodes is a tree exactly when it's **connected** and **acyclic**. Edge count alone isn't enough to prove this — a graph could have exactly `n-1` edges while still containing a cycle in one part and being disconnected in another (e.g. a 3-node triangle plus 2 isolated extra nodes also sums to `n-1` edges but is neither connected nor acyclic). So the real check needs to explicitly detect cycles while processing edges — **union-find** does this naturally: union-ing two nodes that are *already* in the same set means this edge would close a cycle.

Once a cycle-free graph has exactly `n-1` edges, connectivity falls out for free: an acyclic forest with `k` connected components needs exactly `n-k` edges to be fully connected within each component, so `n-1` edges with zero cycles forces `k=1` — a single connected component, i.e. a tree.

---

## Approach

1. If `m != n - 1`, immediately return `false` — a tree must have exactly `n-1` edges.
2. Initialize union-find: each node starts in its own set (`parent[i] = i`), all ranks `0`.
3. For every edge `(u, v)`, try to union their sets via `unionSet`. If `u` and `v` are **already** in the same set, this edge forms a cycle — return `false` immediately.
4. If all `n-1` edges union successfully with no cycle detected, the graph is connected and acyclic → `true`.

**`unionSet(u, v, parent, rank)`** — standard union by rank: find each node's set representative (`findParent`), and if they differ, attach the shorter tree under the taller one (or break ties by picking `pu` and bumping its rank).

**`findParent(u, parent)`** — standard path-compressed find: recursively finds the root, then re-points every visited node directly at that root so future lookups are near `O(1)`.

---

## Code

```cpp
class Solution {
  public:
    // A graph with n nodes is a (connected, acyclic) tree iff it has exactly n-1 edges AND
    // contains no cycle. Edge count alone isn't sufficient (e.g. two separate components, one with
    // a cycle and one isolated node, can also sum to n-1 edges) — so union-find is used below to
    // explicitly detect any cycle while processing the edges; n-1 edges + 0 cycles together also
    // guarantee full connectivity (a forest with n-1 edges across k components would need n-k
    // edges to be acyclic, so n-1 edges acyclic forces k=1).
    bool isTree(int n, int m, vector<vector<int>> &edges) {
        //a tree with n nodes has n-1 edges
        if (m != n - 1)
            return false;

        //initially every node is in its own set
        vector<int> parent(n);
        vector<int> rank(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        //process every edge of the graph
        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            //if both u and v belong to the same set, then there is a cycle in the graph
            if(!unionSet(u, v, parent, rank))
                return false;
        }

        return true; //n-1 edges and no cycle, so the graph is a tree
    }

    // Unions the sets containing u and v; returns false if they were ALREADY in the same set
    // (i.e. this edge would connect two already-connected nodes, forming a cycle).
    bool unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
        int pu = findParent(u, parent);
        int pv = findParent(v, parent);

        if(pu == pv) //both u and v belong to the same set
            return false;

        //union by rank: attach the shorter tree under the taller one to keep find() near O(1)
        if(rank[pu] < rank[pv])
            parent[pu] = pv;
        else if(rank[pu] > rank[pv])
            parent[pv] = pu;
        else {
            parent[pv] = pu;
            rank[pu]++;
        }

        return true;
    }

    // Finds the representative of u's set, with path compression (every visited node gets
    // re-pointed directly at the root) so future lookups along this path are near O(1).
    int findParent(int u, vector<int> &parent) {
        if(parent[u] == u)
            return u;
        return parent[u] = findParent(parent[u], parent);
    }
};
```

---

## Example

Consider `n=5, edges=[[0,1],[0,2],[0,3],[1,4]]`:

```text
m=4=n-1 -> proceed
parent=[0,1,2,3,4], rank=[0,0,0,0,0]

edge(0,1): findParent(0)=0, findParent(1)=1, different sets -> union
  rank[0]==rank[1] -> parent[1]=0, rank[0]++  -> parent=[0,0,2,3,4], rank=[1,0,0,0,0]

edge(0,2): findParent(0)=0, findParent(2)=2, different -> union
  rank[0]=1 > rank[2]=0 -> parent[2]=0  -> parent=[0,0,0,3,4]

edge(0,3): findParent(0)=0, findParent(3)=3, different -> union
  rank[0]=1 > rank[3]=0 -> parent[3]=0  -> parent=[0,0,0,0,4]

edge(1,4): findParent(1)=0 (path-compressed), findParent(4)=4, different -> union
  rank[0]=1 > rank[4]=0 -> parent[4]=0  -> parent=[0,0,0,0,0]

all 4 edges unioned successfully, no cycle detected -> return true
```

Now consider the cyclic case `n=5, edges=[[0,1],[1,2],[2,3],[3,4],[4,0]]`:

```text
m=5 != n-1=4 -> immediately return false (edge count alone already disqualifies it)
```

---

## Complexity

- **Time:** `O(m * α(n))` ≈ `O(m)` — each union/find is near-constant time with path compression + union by rank.
- **Space:** `O(n)` for the `parent` and `rank` arrays.

---

## Pattern to Remember

```text
isTree(n, m, edges):
  if m != n-1: return false
  init union-find with n singleton sets
  for (u, v) in edges:
    if find(u) == find(v): return false   (cycle detected)
    union(u, v)
  return true
```

### Key Idea

> **"Connected and acyclic" is exactly what union-find with cycle detection verifies in one pass: processing every edge and checking "are these two nodes already connected?" before union-ing catches a cycle the instant it would form, and combined with the exact `n-1` edge-count check, that's sufficient to prove full connectivity too — no separate BFS/DFS connectivity pass needed.**
