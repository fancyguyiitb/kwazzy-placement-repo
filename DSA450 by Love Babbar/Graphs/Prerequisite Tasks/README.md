# Prerequisite Tasks

Given `n` tasks and a list of prerequisite pairs `[u, v]` (task `v` depends on task `u`), determines whether all tasks can be completed — which is possible exactly when the prerequisite graph is a **DAG** (no cycles; a cycle would mean some task transitively depends on itself, making it impossible to ever start). Implemented by reusing directed-cycle detection via DFS with a recursion-stack marker (the same technique documented in the [Theory folder's directed-cycle-detection write-up](../Theory/Cycle%20detection/Directed%20graph/Using%20DFS/README.md)).

## Class: `Solution`

| Member | Description |
|---|---|
| `bool prerequisiteTasks(int n, vector<vector<int>>& pre)` | Builds a directed adjacency list from the prerequisite pairs, then runs `dfs()` from every unvisited task and returns whatever the first cycle-detecting `dfs()` call returns. |
| `bool dfs(int node, ...)` | Standard directed-graph cycle detection: marks `node` visited and "on the current recursion path" (`dfsVisited`), and reports `true` the moment a neighbor already on that path is found (a back edge — proof of a cycle). |

## How it works

1. Build the adjacency list `adj` from `pre` (directed, `u -> v` only).
2. For every task `0..n-1` that hasn't been visited yet, run `dfs()` on it (covering tasks not reachable from task `0`, i.e. disconnected components of the dependency graph).
3. `dfs(node, ...)` marks `node` visited and pushes it onto the conceptual "current path" (`dfsVisited[node] = true`), then for each neighbor:
   - If unvisited, recurse; propagate `true` immediately if that recursive call finds a cycle.
   - If already visited **and** still on the current recursion path (`dfsVisited[neighbor]` is `true`), that's a back edge to an ancestor — a cycle — return `true`.
4. Once all neighbors are processed without finding a cycle, `node` is done — clear its `dfsVisited` flag (it's no longer an ancestor of anything) and return `false`.
5. `prerequisiteTasks()` returns the result of whichever `dfs()` call runs — `true` the moment any component reports a cycle, or `false` once every task has been explored with no cycle found anywhere.

## Dry run 1 — a valid DAG (no cycle)

`n = 4`, `pre = [[0,1],[0,2],[1,3],[2,3]]` (a diamond: `0` is a prerequisite for both `1` and `2`, both of which are prerequisites for `3`)

Adjacency list: `0:[1,2]`, `1:[3]`, `2:[3]`, `3:[]`

`dfs(0)` → visits `1` → visits `3` (no neighbors, backtrack, `dfsVisited[3]=false`) → back at `1`, no more neighbors, backtrack, `dfsVisited[1]=false` → back at `0`, next neighbor `2` → visits `3`'s only neighbor check: `3` is already visited, but `dfsVisited[3]` is `false` (already backtracked) → not a cycle, nothing happens → `2` backtracks → `0` backtracks. No cycle found anywhere; `prerequisiteTasks` returns **`false`**.

## Dry run 2 — a cycle

`n = 3`, `pre = [[0,1],[1,2],[2,0]]` (a 3-cycle: `0 → 1 → 2 → 0`)

Adjacency list: `0:[1]`, `1:[2]`, `2:[0]`

`dfs(0)` → visits `1` → visits `2` → neighbor `0` is already visited **and** still `dfsVisited[0]=true` (it's the root of this still-active DFS call chain) → cycle detected, return `true` → propagates back up through `dfs(2)`, `dfs(1)`, `dfs(0)`. `prerequisiteTasks` returns **`true`**.

## Complexity

- Time: O(V + E) — a single DFS pass over the task graph
- Space: O(V) for `visited`, `dfsVisited`, plus O(V) recursion stack depth

## Note — return value appears inverted

As the two dry runs above show, `prerequisiteTasks` returns `false` for the **valid** DAG (dry run 1 — tasks *can* be completed) and `true` for the **cyclic** graph (dry run 2 — tasks *cannot* be completed). This is the opposite of the convention this class of problem normally uses (e.g. LeetCode's "Course Schedule": return `true` if all tasks/courses *can* be finished, `false` if they can't) — which the function's own name, `prerequisiteTasks`, and its comment ("it has to be a DAG for the tasks to be completed") both suggest is the intended contract here too. Since `prerequisiteTasks()` simply forwards whatever `dfs()` (a cycle-detector, correctly returning `true` exactly when a cycle exists) returns, the fix — if this inverted convention is indeed unintended — would be to negate it: return `!dfs(...)` results throughout (i.e. `true` once every component is confirmed cycle-free, `false` the moment any cycle is found), rather than passing the raw cycle-detection result straight through.
