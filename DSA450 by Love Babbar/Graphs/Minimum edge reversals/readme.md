# Minimum Edge Reversals

## Problem

Given `n` nodes and a list of **directed** `edges[i] = [u, v]`, and a `src` and `dst`, find the **minimum number of edges that must be reversed** so that there's a path from `src` to `dst`. Return `-1` if no such path exists even after reversing any subset of edges.

Examples:

```text
n = 4, edges = [[0,1],[1,2],[2,3]], src = 3, dst = 0 → 3   (all 3 edges point the wrong way)
n = 3, edges = [[0,1],[2,1]],       src = 0, dst = 2 → 2   (reverse both edges: 0->1 becomes usable, 1->2 needed too)
```

---

## Intuition

Reframe the problem as a **shortest path** problem: build a graph where following a directed edge in its original direction costs `0` (it's already usable), and following it backwards costs `1` (it has to be reversed first). Then "minimum number of reversals to get from `src` to `dst`" is exactly "shortest weighted path from `src` to `dst`" in this new graph, where every edge weight is `0` or `1`. Since weights are only `0` or `1` (not arbitrary), the full overhead of Dijkstra's priority queue isn't needed — a **0-1 BFS** using a deque achieves the same result in linear time.

---

## Approach

1. **Build the weighted graph:** for every directed edge `u → v`, add `(v, 0)` to `adj[u]` (travel forward for free) and `(u, 1)` to `adj[v]` (travel backward costs one reversal).
2. **0-1 BFS from `src`:**
   - `dist[]` initialized to `INT_MAX`, `dist[src] = 0`.
   - Use a `deque<int>` instead of a regular queue: push `src`.
   - Repeatedly pop from the **front**. For each neighbor reachable via an edge of weight `0` or `1`, relax as usual (`dist[node] + edgeWeight < dist[nextNode]`).
   - The key trick: when a `0`-weight edge produces an improvement, push the neighbor to the **front** of the deque (it should be explored immediately, before anything already waiting); when a `1`-weight edge produces an improvement, push to the **back** (it waits its turn). This keeps the deque approximately sorted by distance, giving the same guarantees as Dijkstra without needing a heap.
   - A node can be pushed multiple times if it gets relaxed more than once; that's fine — `dist[node]` is always read fresh at pop time, so any stale queue entry just does redundant (not incorrect) work.
3. Return `dist[dst]`, or `-1` if it's still `INT_MAX` (unreachable).

---

## Code

```cpp
class Solution {
  public:
    int minimumEdgeReversal(vector<vector<int>> &edges, int n, int src, int dst) {
        // build a weighted graph out of the DIRECTED input edges: travelling an edge in its
        // original direction is free (weight 0), travelling it backwards means it has to be
        // reversed first, costing 1. This turns "fewest reversals" into a shortest-path problem.
        unordered_map<int, vector<pair<int, int>>> adj;
        for (auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            //add the edge with weight 0 for the original direction
            adj[u].push_back({v, 0});
            //add the edge with weight 1 for the reversed direction
            adj[v].push_back({u, 1});
        }

        //since edge weights are either 0 or 1, we can use 0-1 BFS to find the minimum edge reversals
        // (a deque-based Dijkstra variant: 0-weight relaxations go to the front so they're processed
        // before any 1-weight edge already queued, keeping the deque roughly sorted by distance)
        vector<int> dist(n + 1, INT_MAX);
        deque<int> q;
        dist[src] = 0;
        q.push_back(src);

        while (!q.empty()) {
            int node = q.front();
            q.pop_front();

            // dist[node] is always read fresh here, so even if `node` was pushed multiple times
            // (once per relaxation that improved it), every pop uses its current best distance —
            // stale queue entries just do redundant (but harmless) work instead of corrupting dist[]
            for (auto nbr : adj[node]) {
                int nextNode = nbr.first;
                int edgeWeight = nbr.second;

                if (dist[node] + edgeWeight < dist[nextNode]) {
                    dist[nextNode] = dist[node] + edgeWeight;

                    // free (0-cost) moves should be explored before any pending 1-cost move,
                    // so they jump to the front instead of waiting at the back of the deque
                    if(edgeWeight == 0)
                        q.push_front(nextNode);
                    else
                        q.push_back(nextNode);
                }
            }
        }
        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};
```

---

## Example

Consider `n = 3`, `edges = [[0,1],[2,1]]`, `src = 0`, `dst = 2`:

```text
adj[0] = [(1,0)]              // 0->1 forward, free
adj[1] = [(0,1), (2,1)]       // 1->0 costs 1 (reverse of 0->1); 1->2 costs 1 (reverse of 2->1)
adj[2] = [(1,0)]              // 2->1 forward, free

dist = [0, INF, INF], q = [0]

pop 0: neighbor 1, weight 0 → dist[1] = 0+0 = 0 → push_front(1) → q = [1]

pop 1: neighbor 0, weight 1 → dist[0]=0, 0+1=1 not < 0 → skip
       neighbor 2, weight 1 → dist[2] = 0+1 = 1 → push_back(2) → q = [2]

pop 2: neighbor 1, weight 0 → dist[1]=0, 0+0=0 not < 0 → skip

dist[dst] = dist[2] = 1
```

`minimumEdgeReversal` returns **1** — reverse the edge `2→1` so the path `0 → 1 → 2` becomes traversable.

---

## Complexity

- **Time:** `O(V + E)` — 0-1 BFS visits each edge a bounded number of times (amortized constant, since each relaxation strictly decreases a node's `dist` by at least 1 down to a small range of possible values).
- **Space:** `O(V + E)` for the adjacency list, `dist` array, and deque.

---

## Pattern to Remember

```text
build graph: original edge direction = weight 0, reversed direction = weight 1
0-1 BFS from src using a deque:
  relax neighbor, if weight 0 → push_front (explore immediately)
                  if weight 1 → push_back  (explore later)
answer = dist[dst]  (or -1 if unreachable)
```

### Key Idea

> **When edge weights are restricted to just `{0, 1}`, a deque replaces Dijkstra's priority queue — pushing 0-cost relaxations to the front and 1-cost ones to the back keeps the deque sorted by distance "for free," turning an `O((V+E) log V)` shortest-path problem into an `O(V+E)` one.**
