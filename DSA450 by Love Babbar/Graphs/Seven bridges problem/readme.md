# Seven Bridges of Königsberg (Eulerian Path)

## Problem

Given an undirected graph with `V` vertices and adjacency list `adj`, determine whether the graph has an **Eulerian path** — a walk that uses **every edge exactly once** (vertices may repeat, edges may not).

This is the classic "Seven Bridges of Königsberg" problem: the historical puzzle asked whether a walk exists crossing each of the city's 7 bridges exactly once. Euler proved it's impossible for that particular graph, and in doing so established the general rule this file implements.

Examples:

```text
adj = [[1],[0,2],[1]]        (a simple path 0-1-2)                     → true   (2 odd-degree vertices: 0 and 2)
adj = [[1,2],[0,2],[0,1]]    (a triangle)                               → true   (0 odd-degree vertices: an Eulerian circuit)
adj = [[1,2,3],[0],[0],[0]]  (a "star": center connected to 3 leaves)   → false  (4 odd-degree vertices)
```

---

## Intuition

**Euler's theorem**: a connected undirected graph has an Eulerian path if and only if it has **exactly 0 or 2 vertices of odd degree**.

- **0 odd-degree vertices** → an Eulerian **circuit** exists (start and end at the same vertex), which is also trivially a valid Eulerian path.
- **Exactly 2 odd-degree vertices** → an Eulerian path exists, and it must start at one of those two vertices and end at the other (every other vertex is entered and exited an equal number of times, which requires even degree; the two odd-degree vertices are where the walk starts/ends, each used one more time than it's revisited).
- **Any other count of odd-degree vertices** → no Eulerian path can exist.

The other necessary condition is **connectivity**: all edges must belong to a single connected component. Isolated vertices (degree `0`) don't matter — they just aren't touched by the walk — but any vertex with at least one edge must be reachable from any other edge-bearing vertex, otherwise there's no way to traverse all edges in one continuous walk.

---

## Approach

**`isEulerianPath(V, adj)`:**

1. Compute each vertex's `degree` (size of its adjacency list).
2. Count `oddCount` = number of vertices with odd degree.
3. If `oddCount` isn't `0` or `2`, return `false` immediately (violates Euler's theorem).
4. Find any `start` vertex with `degree > 0` (skip isolated vertices). If none exists (`start == -1`), the graph has no edges at all — an Eulerian path trivially exists (the empty walk) → return `true`.
5. **Connectivity check**: run `dfs(start, adj, visited)` from that vertex.
6. Scan all vertices: if any vertex has `degree > 0` but was never visited by the DFS, the edge-bearing vertices aren't all connected → return `false`.
7. Otherwise, both conditions hold → return `true`.

**`dfs(node, adj, visited)`:** standard recursive DFS — mark `node` visited, then recurse into every unvisited neighbor.

---

## Code

```cpp
class Solution {
    public:
        // standard undirected-graph DFS, used only to check that every non-isolated vertex is
        // reachable from `start` (a prerequisite for an Eulerian path to exist)
        void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
            visited[node] = true;
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    dfs(neighbor, adj, visited);
                }
            }
        }

        // An undirected graph has an Eulerian path (a walk using every edge exactly once) iff:
        //   1. it has exactly 0 or 2 vertices of odd degree, AND
        //   2. every edge belongs to a single connected component (isolated vertices don't matter)
        bool isEulerianPath(int V, vector<vector<int>>& adj) {
            //calculate the degree of each vertex
            vector<int> degree(V, 0);
            for(int i = 0; i < V; i++) {
                degree[i] = adj[i].size();
            }

            //count the number of vertices with odd degree
            int oddCount = 0;
            for(int i = 0; i < V; i++) {
                if(degree[i] % 2 != 0) {
                    oddCount++;
                }
            }

            //if the number of vertices with odd degree neither 0 nor 2, then the graph doesnt have an Eulerian path
            // (0 odd-degree vertices => an Eulerian CIRCUIT exists, which is also a valid Eulerian path;
            // exactly 2 odd-degree vertices => any Eulerian path must start/end at those two vertices)
            if(oddCount != 0 && oddCount != 2) {
                return false;
            }

            // Find a non-isolated vertex
            int start = -1;

            for (int i = 0; i < V; i++) {
                if (degree[i] > 0) {
                    start = i;
                    break;
                }
            }

            // No edges means an Eulerian path trivially exists
            if (start == -1)
                return true;

            // Check connectivity: every vertex that actually has an edge must be reachable from any
            // single starting vertex with an edge — isolated (degree 0) vertices are irrelevant to
            // whether the edges themselves form one connected trail
            vector<bool> visited(V, false);
            dfs(start, adj, visited);

            for (int i = 0; i < V; i++) {
                if (degree[i] > 0 && !visited[i]) {
                    return false;
                }
            }

            return true;
        }
};
```

---

## Example

Consider the original Königsberg bridge graph: 4 landmasses (vertices `A, B, C, D`) connected by 7 bridges, where every vertex has **odd** degree (`A: 3, B: 5, C: 3, D: 3` in the classical layout):

```text
degree = [3, 5, 3, 3]   (all four vertices have odd degree)
oddCount = 4

oddCount != 0 && oddCount != 2 → return false immediately
```

`isEulerianPath` returns **false** — matching Euler's original 1736 proof that no such walk exists.

Now consider a simple triangle `adj = [[1,2],[0,2],[0,1]]` (`V=3`):

```text
degree = [2, 2, 2]   (every vertex has even degree)
oddCount = 0 → passes the odd-degree check

start = 0 (first vertex with degree > 0)
dfs(0, adj, visited): visits 0 -> 1 -> 2 (all reachable) → visited = [true, true, true]

all vertices with degree > 0 are visited → return true
```

`isEulerianPath` returns **true** — an Eulerian circuit exists (e.g. `0 → 1 → 2 → 0`).

---

## Complexity

- **Time:** `O(V + E)` — computing degrees and the odd-count is `O(V + E)` (summing adjacency list sizes), and the DFS visits every vertex and edge once.
- **Space:** `O(V)` for `degree` and `visited`, plus `O(V)` recursion depth for `dfs` in the worst case.

---

## Pattern to Remember

```text
Eulerian path exists  <=>  (0 or 2 vertices have odd degree)  AND  (all edge-bearing vertices are connected)
Eulerian circuit exists  <=>  0 vertices have odd degree  AND  connected   (special case: also a valid Eulerian path)
```

### Key Idea

> **Every time a walk passes through a vertex without starting or ending there, it uses up degree in pairs (one edge in, one edge out) — so a vertex can only be a legitimate start or end point of an Eulerian path if it has odd degree, which is exactly why the count of odd-degree vertices must be 0 (no start/end needed, a circuit) or 2 (exactly one start and one end).**
