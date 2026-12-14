# Topological Sort (DFS)

Produces a linear ordering of the vertices of a directed acyclic graph (DAG) such that for every directed edge `u -> v`, `u` appears before `v` in the ordering, using DFS finish-order and a stack, given the graph as an edge list.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> topoSort(int V, vector<vector<int>>& edges)` | Builds an adjacency list from `edges`, runs DFS on every unvisited component, then drains a stack of "finished" nodes to produce the ordering. |
| `void dfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, stack<int> &st)` | Recursively visits `node`'s unvisited neighbors first, then pushes `node` onto `st` once all of them are done. |

## Intuition

A node can only be placed in the topological order once everything it depends on (everything reachable from it) has already been placed before... no — the other way round: `u` must come before `v` for every edge `u -> v`, so `u` can only be "finalized" into the ordering *after* all of its outgoing neighbors have already been finalized. That's exactly what a DFS post-order (finish time) gives you: a node finishes only after every node reachable from it has already finished.

So the trick is: run DFS, and every time a node is *done* (no more unvisited neighbors left to explore from it), push it onto a stack. The node that finishes DFS last overall (typically a "sink" with no outgoing edges, or a node whose entire downstream subtree is done first) ends up at the bottom of the pile of things pushed so far, and a genuine source (nothing depends on going through it first) ends up finishing last and sitting on top of the stack. Popping the stack from top to bottom therefore yields dependencies-before-dependents — the topological order.

This only works because the graph is a DAG. If there were a cycle, some node would need to finish before a node that itself needs to finish before the first node — a contradiction — which is why topological sort is undefined on cyclic graphs (this is unrelated to, but conceptually paired with, cycle detection via DFS).

## How it works

1. `topoSort()` converts the edge list into an adjacency list (directed, `u -> v` only).
2. It iterates over all vertices `0..V-1`, calling `dfs()` on any unvisited vertex, to cover components not reachable from vertex 0.
3. `dfs(node)` marks `node` visited, then recurses into every unvisited neighbor first — so the entire subtree reachable from `node` gets fully explored (and pushed onto `st`) before `dfs(node)` itself does anything else.
4. Only after the loop over all neighbors finishes does `dfs(node)` push `node` onto `st`. This is the post-order step: a node is pushed strictly after all nodes reachable from it are already pushed.
5. Back in `topoSort()`, once all components are explored, `st` holds nodes with the "most dependent" node (last to finish) on top and the "most depended-upon" node (first to finish, deepest sink) at the bottom. Popping `st` from top to bottom and appending to `ans` therefore produces a valid topological order.

## Dry run

Edges: `[[5,0],[4,0],[5,2],[2,3],[3,1],[4,1]]`, `V = 6`

```
5 → 0        5 → 2 → 3 → 1
4 → 0        4 → 1
```

Adjacency list: `0:[]`, `1:[]`, `2:[3]`, `3:[1]`, `4:[0,1]`, `5:[0,2]`

Outer loop calls `dfs(0)` first (vertex 0 is unvisited):

| Call | visited so far | Action | Push to stack |
|---|---|---|---|
| `dfs(0)` | {0} | no neighbors | push `0` → stack: `[0]` |
| *(outer loop, i=1)* `dfs(1)` | {0,1} | no neighbors | push `1` → stack: `[0,1]` |
| *(outer loop, i=2)* `dfs(2)` | {0,1,2} | neighbor 3 unvisited → recurse |  |
| `dfs(3)` | {0,1,2,3} | neighbor 1 already visited → skip | push `3` → stack: `[0,1,3]` |
| *(back in `dfs(2)`)* | {0,1,2,3} | done with neighbors | push `2` → stack: `[0,1,3,2]` |
| *(outer loop, i=3,4)* `dfs(4)` | {0,1,2,3,4} | neighbors 0,1 already visited → skip both | push `4` → stack: `[0,1,3,2,4]` |
| *(outer loop, i=5)* `dfs(5)` | {0,1,2,3,4,5} | neighbors 0,2 already visited → skip both | push `5` → stack: `[0,1,3,2,4,5]` |

Popping the stack top-to-bottom gives `ans = [5, 4, 2, 3, 1, 0]`. Check every original edge against this order: `5→0` ✓ (5 before 0), `4→0` ✓, `5→2` ✓, `2→3` ✓, `3→1` ✓, `4→1` ✓. All satisfied — this is a valid topological order (not the *only* valid one; e.g. `[4,5,2,3,1,0]` also works, since topological order is generally not unique).

## Complexity

- Time: O(V + E)
- Space: O(V) for the `visited` map, the stack, and the recursion stack
