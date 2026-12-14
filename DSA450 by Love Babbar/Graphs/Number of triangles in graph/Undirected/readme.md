# Number of Triangles in an Undirected Graph

## Problem

Given `n` vertices and a list of undirected `edges`, count the number of **triangles** — sets of 3 mutually connected vertices — in the graph.

Examples:

```text
n = 3, edges = [[1,2],[2,3],[1,3]] → 1   (the 3 vertices form one triangle)
n = 4, edges = [[1,2],[2,3],[1,3],[3,4]] → 1   (only {1,2,3} is a triangle; 4 isn't connected to enough vertices)
```

---

## Intuition

A triangle `{a, b, c}` shows up as an edge `a-b`, an edge `b-c`, and a closing edge `c-a`. So the approach walks every possible 2-edge path `i → j → k` (using the adjacency list) and checks whether a 3rd edge `k → i` exists to close it into a triangle. Since the graph is undirected and a triangle can be traversed starting from any of its 3 vertices in either of 2 directions, each real triangle gets counted **6 times** (`3 starting vertices × 2 directions`) — so the raw count is divided by `6` at the end.

---

## Approach

1. **Build the adjacency list**, adding both directions for every edge (`u-v` implies both `adj[u]` gets `v` and `adj[v]` gets `u`).
2. **Triple nested loop**: for every vertex `i`, for every neighbor `j` of `i`, for every neighbor `k` of `j`, check whether `i` appears in `adj[k]` (i.e. `k-i` is also an edge). If so, `i-j-k-i` is a closed triangle — increment `triangleCount`.
3. **Divide by 6**: for a real triangle `{a,b,c}`, this triple loop finds it once for every `(starting vertex, direction)` pair — `3` choices of starting vertex times `2` traversal directions (`a→b→c→a` and `a→c→b→a`) — so the raw count over-counts by exactly `6x`.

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
            adj[v].push_back(u); // For undirected graph, add both directions
        }

        //count triangles
        // for every ordered triple (i, j, k) with i-j, j-k edges, check whether k-i closes the
        // triangle. Each undirected triangle {a,b,c} gets found once for every (starting vertex,
        // traversal direction) combination: 3 choices of starting vertex x 2 directions = 6 times.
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

        return triangleCount / 6; //each triangle is counted 6 times
    }
};
```

---

## Example

Consider `n = 3`, `edges = [[1,2],[2,3],[1,3]]` (one triangle):

```text
adj[1] = [2,3], adj[2] = [1,3], adj[3] = [2,1]

i=1: j=2: k=1 -> adj[1] has 1? no.  k=3 -> adj[3] has 1? yes -> count++
     j=3: k=2 -> adj[2] has 1? yes -> count++.  k=1 -> adj[1] has 1? no.
i=1 contributes 2

i=2: j=1: k=2 -> adj[2] has 2? no.  k=3 -> adj[3] has 2? yes -> count++
     j=3: k=2 -> adj[2] has 2? no.  k=1 -> adj[1] has 2? yes -> count++
i=2 contributes 2

i=3: j=2: k=1 -> adj[1] has 3? yes -> count++.  k=3 -> adj[3] has 3? no.
     j=1: k=2 -> adj[2] has 3? yes -> count++.  k=3 -> adj[3] has 3? no.
i=3 contributes 2

triangleCount = 6, 6 / 6 = 1
```

`countTriangles` returns **1** — matching the single triangle `{1,2,3}`.

---

## Complexity

- **Time:** `O(V · d^2)` where `d` is the average/max degree — each vertex `i` fans out to its neighbors `j`, then each `j`'s neighbors `k`, and each check is a linear scan of `adj[k]` (worst case `O(d)`), so roughly `O(V · d^3)` in the worst case; using an `unordered_set` per adjacency list instead of `find` on a `vector` would drop the innermost check to `O(1)`.
- **Space:** `O(V + E)` for the adjacency list.

---

## Pattern to Remember

```text
for i in vertices:
  for j in adj[i]:
    for k in adj[j]:
      if i in adj[k]: triangleCount++     // i-j-k-i closes a triangle
return triangleCount / 6                   // undirected: 3 starting vertices x 2 directions
```

### Key Idea

> **Counting closed 3-paths and dividing out the overcount is a simple, general way to count triangles — the divisor (`6` here) comes directly from how many distinct ways the same triangle can be "discovered" by the traversal, which for an undirected graph is every vertex as a start times every direction around the cycle.**
