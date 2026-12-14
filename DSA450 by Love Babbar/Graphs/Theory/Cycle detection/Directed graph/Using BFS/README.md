# Cycle Detection in Directed Graph (BFS via Kahn's Algorithm)

Detects whether a directed graph contains a cycle by attempting a Kahn's-algorithm topological sort and checking whether every vertex could be placed, given the graph as an edge list.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool isCyclic(int V, vector<vector<int>> &edges)` | Builds an adjacency list from `edges`, runs `bfs()` to attempt a topological sort, and reports a cycle if not all `V` vertices made it into the order. |
| `vector<int> bfs(int V, vector<vector<int>> &adj)` | Kahn's algorithm: repeatedly processes vertices whose in-degree has dropped to 0, exactly as in the [BFS topological sort](../../../Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/README.md) solution. |

## Intuition

Topological sort is only well-defined on a DAG — a graph with a cycle has no valid "everything's prerequisites come first" ordering, because every node in a cycle is (transitively) its own prerequisite. Kahn's algorithm builds the order by repeatedly peeling off nodes whose in-degree has reached 0 (no unsatisfied prerequisites). If a cycle exists, every node inside that cycle always has at least one prerequisite living inside the same cycle, so its in-degree can never reach 0 through this process — it's permanently stuck waiting on something that is itself waiting on it. Those nodes simply never get pushed to the queue and never make it into the answer.

This gives a clean cycle test for free: run Kahn's algorithm and count how many nodes it managed to place. If it placed all `V` of them, no node was ever stuck, which means there was no unbreakable prerequisite loop — the graph is acyclic. If it placed fewer than `V`, whatever's missing is deadlocked in a cycle.

This is the BFS-friendly counterpart to the [DFS-based cycle detection](../Using%20DFS/README.md), which instead tracks a `dfsVisited` "on the current recursion path" flag to catch a back edge directly. Both detect the same thing, but Kahn's approach detects it indirectly, as a side effect of topological sort getting stuck, rather than directly spotting a back edge during traversal. Plain BFS traversal, without the in-degree/topological-sort framing, cannot detect a directed cycle at all (as the file's own comment notes) — following only forward directed edges from a start node can't distinguish "converged here from two branches" from "looped back here," which is exactly the ambiguity in-degree tracking resolves.

## How it works

1. `isCyclic()` converts the edge list into an adjacency list (directed, `u -> v` only).
2. It calls `bfs()`, which runs Kahn's algorithm: compute every node's in-degree, seed a queue with all in-degree-0 nodes, then repeatedly pop a node, append it to `ans`, and decrement the in-degree of each of its neighbors — pushing any neighbor whose in-degree drops to 0.
3. Back in `isCyclic()`, compare `topoSort.size()` to `V`:
   - If they're equal, every vertex was eventually freed of its prerequisites and placed — the graph is a DAG, so return `false` (no cycle).
   - If `topoSort.size() < V`, at least one vertex never reached in-degree 0 — it's stuck in a cycle — so return `true`.

## Dry run — graph *with* a cycle

Edges: `[[0,1],[1,2],[2,3],[3,1]]`, `V = 4`

```
0 → 1 → 2 → 3
    ↑_________|
```

Adjacency list: `0:[1]`, `1:[2]`, `2:[3]`, `3:[1]`

In-degrees: `0:0`, `1:2` (from 0, 3), `2:1` (from 1), `3:1` (from 2)

Initial queue (in-degree 0): `[0]`

| Step | Pop | ans so far | In-degree updates | New pushes |
|---|---|---|---|---|
| 1 | `0` | `[0]` | neighbor 1: `indegree[1]` 2→1 | none (didn't reach 0) |

The queue is now empty — `1` still has in-degree 1 (from node `3`, which itself never gets processed because it depends on `2`, which depends on `1`, which depends on `3`: a closed loop with no entry point). `ans = [0]`, size `1 < V (4)`.

Back in `isCyclic()`: `topoSort.size() == 1 != 4`, so it returns `true` — a cycle is correctly detected. Note nodes `1, 2, 3` form the cycle and never individually reach in-degree 0, precisely because each one's only "missing prerequisite" is another node inside the same cycle.

## Counter-example — graph *without* a cycle (same diamond DAG as the DFS README)

Edges: `[[0,1],[0,2],[1,3],[2,3]]`, `V = 4`

```
      0
     / \
    1   2
     \ /
      3
```

In-degrees: `0:0`, `1:1`, `2:1`, `3:2`

Initial queue: `[0]` → pop `0`, decrement `1` and `2` to in-degree 0, push both → pop `1`, decrement `3` to 1 (not yet 0) → pop `2`, decrement `3` to 0, push it → pop `3`. Final `ans` has all 4 nodes, so `isCyclic()` returns `false`. Node `3` being reached via two edges (from both `1` and `2`) never causes a false cycle report, because in-degree only reaches 0 once *both* of its prerequisites have actually been placed — it doesn't matter that it was pointed at twice, only that it eventually became fully unblocked.

## Complexity

- Time: O(V + E)
- Space: O(V) for `indegree`, the queue, and `ans`
