# Topological Sort (BFS — Kahn's Algorithm)

Produces a linear ordering of the vertices of a directed acyclic graph (DAG) such that for every directed edge `u -> v`, `u` appears before `v` in the ordering, using BFS driven by in-degree counts (Kahn's algorithm), given the graph as an edge list.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> topoSort(int V, vector<vector<int>> &edges)` | Builds an adjacency list from `edges`, computes each node's in-degree, repeatedly processes nodes with in-degree 0 via BFS, and returns the resulting order. |

## Intuition

A node can only be placed in the topological order once **all** of its prerequisites (all nodes with an edge pointing into it) have already been placed. A node's in-degree — the count of incoming edges — is exactly a live counter of "how many prerequisites does this node still have outstanding." A node is safe to place the moment its in-degree hits 0.

Kahn's algorithm turns this into a simulation: start with every node whose in-degree is already 0 (no prerequisites — safe to go first) in a queue. Repeatedly pop a node, add it to the answer, and tell its neighbors "one of your prerequisites is now satisfied" by decrementing their in-degree. Whenever a neighbor's in-degree drops to 0, all of its prerequisites are now satisfied, so it becomes safe to place too — push it onto the queue. This is essentially the same process as peeling layers off an onion: peel off everything with no remaining dependencies, then whatever becomes dependency-free next, and so on, until nothing is left.

Unlike the DFS approach (which discovers the order backwards via post-order finish times and needs a stack to reverse it), Kahn's algorithm discovers the order forwards, directly, which is often more intuitive. It also gives a free-standing cycle check: if the graph has a cycle, every node in that cycle always has at least one unsatisfied prerequisite, so its in-degree never reaches 0 and it's never pushed to the queue — the returned `ans` ends up shorter than `V`. (This implementation doesn't check for that, but it's the natural extension: `if (ans.size() != V) // cycle exists`.)

## How it works

1. `topoSort()` converts the edge list into an adjacency list (directed, `u -> v` only).
2. It computes `indegree[nbr]` for every node by scanning every adjacency list and incrementing the count for each neighbor found — this counts, for each node, how many edges point *into* it.
3. It seeds the queue `q` with every node whose in-degree is 0 — these have no prerequisites and can legally come first.
4. It then runs a standard BFS: pop the front node, append it to `ans` (it's now placed in the order), and for each of its neighbors, decrement `indegree[nbr]` (one of that neighbor's prerequisites — the node just placed — is now satisfied). If a neighbor's in-degree reaches exactly 0, push it, since all of its prerequisites are now placed.
5. This repeats until the queue is empty, and `ans` — built strictly in the order nodes were popped — is a valid topological order.

## Dry run

Edges: `[[5,0],[4,0],[5,2],[2,3],[3,1],[4,1]]`, `V = 6`

```
5 → 0        5 → 2 → 3 → 1
4 → 0        4 → 1
```

Adjacency list: `0:[]`, `1:[]`, `2:[3]`, `3:[1]`, `4:[0,1]`, `5:[0,2]`

In-degrees (count of incoming edges): `0:2` (from 5,4), `1:2` (from 3,4), `2:1` (from 5), `3:1` (from 2), `4:0`, `5:0`

Initial queue (in-degree 0): `[4, 5]`

| Step | Pop | ans so far | In-degree updates | New in-degree-0 pushes |
|---|---|---|---|---|
| 1 | `4` | `[4]` | neighbors 0,1: `indegree[0]` 2→1, `indegree[1]` 2→1 | none (neither hits 0) |
| 2 | `5` | `[4,5]` | neighbors 0,2: `indegree[0]` 1→0, `indegree[2]` 1→0 | push `0`, push `2` — queue: `[0,2]` |
| 3 | `0` | `[4,5,0]` | no neighbors | — |
| 4 | `2` | `[4,5,0,2]` | neighbor 3: `indegree[3]` 1→0 | push `3` — queue: `[3]` |
| 5 | `3` | `[4,5,0,2,3]` | neighbor 1: `indegree[1]` 1→0 | push `1` — queue: `[1]` |
| 6 | `1` | `[4,5,0,2,3,1]` | no neighbors | — |

Queue empties, `ans = [4, 5, 0, 2, 3, 1]`. Check every original edge: `5→0` ✓ (5 before 0), `4→0` ✓, `5→2` ✓, `2→3` ✓, `3→1` ✓, `4→1` ✓. All satisfied — a valid topological order (note it differs from the DFS-based README's `[5,4,2,3,1,0]` for the same graph, since topological order is generally not unique; both are correct).

## Complexity

- Time: O(V + E)
- Space: O(V) for `indegree` and the queue
