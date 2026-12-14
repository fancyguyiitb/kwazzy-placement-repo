# Cycle Detection in Directed Graph (DFS)

Detects whether a directed graph contains a cycle, using DFS with a recursion-stack marker, given the graph as an edge list. BFS alone cannot detect cycles in a directed graph (edges are one-way), so DFS is required — this is noted in the file's top comment.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool isCyclic(int V, vector<vector<int>> &edges)` | Builds an adjacency list from `edges`, then runs DFS on every unvisited component to check for a cycle. Returns `true` if any component contains a cycle. |
| `bool dfs(int node, vector<vector<int>> &adj, unordered_map<int,bool> &visited, unordered_map<int,bool> &dfsVisited)` | Recursively visits `node`, tracking both global visitation and the current recursion path. Returns `true` if a cycle is found. |

## Intuition

A directed graph has a cycle exactly when DFS finds a **back edge** — an edge that points from the node currently being explored to one of its own ancestors in the DFS call tree (i.e. a node that is still "in progress", somewhere above it on the current path). Walk it back to a real-world picture: imagine you're exploring the graph by walking edges, and you keep a breadcrumb trail of the path you're currently on. If you ever step onto a node that's *already a breadcrumb on your current trail*, you've walked in a loop — that's the cycle. If you step onto a node you've visited before but that isn't on your current trail (you finished exploring it earlier and walked away), that's not a loop, it's just two different paths converging on the same node, which is completely normal in a DAG.

This is why the algorithm needs **two** pieces of state per node instead of one:

- `visited` — "have I ever finished/started exploring this node, in any DFS call, ever?" This is the standard "don't redo work" flag, and it never gets unset. It's what makes the algorithm O(V + E) instead of exponential.
- `dfsVisited` — "is this node currently an ancestor of where I am right now?", i.e. is it on the call stack of the *current* DFS path. This flag is set when we enter a node and **cleared again when we finish exploring it and return** (backtrack), because at that point it's no longer an ancestor of anything.

Conceptually each node passes through three states, often called white → gray → black in textbooks:
- **White** (`visited=false`): untouched.
- **Gray** (`visited=true`, `dfsVisited=true`): currently being explored — on the active path, an ancestor of whatever we're looking at now.
- **Black** (`visited=true`, `dfsVisited=false`): fully explored and popped off the path — safe to encounter again from anywhere else in the graph.

A cycle exists **if and only if** DFS ever encounters a gray node again (an edge into something still on the stack). Encountering a black node is always fine, no matter how many different ancestors point to it — that's just DFS confirming "yes, this subtree is fully explored," not looping back on itself.

This is also exactly why an **undirected**-graph cycle check (which just tracks a `parent` and flags "visited neighbor that isn't my parent") doesn't carry over to directed graphs: in a directed graph, an edge from a black node's "family" pointing at us doesn't count as a cycle at all, and a plain "have I seen this node before" check (as in the undirected version) would misfire on the diamond DAG below. Directed cycle detection has to ask "on my current path," not "anywhere in the graph," which is precisely what `dfsVisited` encodes and `visited` alone cannot.

## How it works

1. `isCyclic()` converts the edge list into an adjacency list (directed, so each edge `u -> v` is added only one way — unlike the undirected version, there's no reverse `v -> u` edge to worry about being mistaken for a "coming back the way we came" case).
2. It iterates over all vertices `0..V-1`, running `dfs()` on any unvisited vertex. This outer loop exists because the graph may be **disconnected** (or, for a directed graph, simply not reachable from vertex 0) — without it, a cycle sitting in a component with no edge from vertex 0 would never be explored.
3. `dfs(node)` marks `node` gray — `visited[node] = true` and `dfsVisited[node] = true` — meaning "I am now walking through this node, remember it's on my current trail." Then, for each neighbor `nbr` of `node`:
   - **White neighbor** (`!visited[nbr]`): unexplored, so recurse into it. If that recursive call reports a cycle, propagate `true` immediately (the cycle was found deeper in the tree; no need to keep looking at other neighbors).
   - **Gray neighbor** (`visited[nbr] && dfsVisited[nbr]`): `nbr` is still on the current path — we've walked back onto our own trail. This is a back edge → **cycle found**, return `true`.
   - **Black neighbor** (`visited[nbr] && !dfsVisited[nbr]`): already fully explored via some other path and no longer an ancestor — this is just a converging path, not a cycle, so do nothing and move to the next neighbor.
4. Once every neighbor of `node` has been processed without finding a cycle, `node` is done — turn it black by clearing `dfsVisited[node] = false` (it leaves the current trail) and return `false` up to the caller.

The key idea, restated: `visited` alone can't detect a directed cycle, because a node can legitimately be reached twice through different paths in a DAG (see the counter-example below). `dfsVisited` narrows this down to "is this node an **ancestor** of the current node on the active call stack" — only then does a repeat visit mean a back edge, i.e. a cycle.

## Dry run — graph *with* a cycle

Edges: `[[0,1],[1,2],[2,3],[3,1]]`, `V = 4`

```
0 → 1 → 2 → 3
    ↑_________|
```

Adjacency list: `0:[1]`, `1:[2]`, `2:[3]`, `3:[1]`

| Call | visited (T=true) | dfsVisited | Action |
|---|---|---|---|
| `dfs(0)` | {0} | {0} | neighbor 1 unvisited → recurse |
| `dfs(1)` | {0,1} | {0,1} | neighbor 2 unvisited → recurse |
| `dfs(2)` | {0,1,2} | {0,1,2} | neighbor 3 unvisited → recurse |
| `dfs(3)` | {0,1,2,3} | {0,1,2,3} | neighbor 1: `visited[1]` is true **and** `dfsVisited[1]` is true → **cycle found**, return `true` |

The `true` propagates back up through `dfs(2)` → `dfs(1)` → `dfs(0)` → `isCyclic` returns `true`. Node `1` is caught because when `dfs(3)` looks at it, `1` is still on the active recursion stack (an ancestor of `3`), which is exactly what a back edge looks like.

## Counter-example — graph *without* a cycle (revisited node, no cycle)

Edges: `[[0,1],[0,2],[1,3],[2,3]]`, `V = 4` (a diamond-shaped DAG)

```
      0
     / \
    1   2
     \ /
      3
```

Adjacency list: `0:[1,2]`, `1:[3]`, `2:[3]`, `3:[]`

Node `3` is reached twice — once via `0→1→3`, once via `0→2→3` — so a check based on `visited` alone would wrongly flag this as a cycle. Tracing `dfsVisited` shows why it isn't one:

| Call | visited | dfsVisited | Action |
|---|---|---|---|
| `dfs(0)` | {0} | {0} | neighbor 1 unvisited → recurse |
| `dfs(1)` | {0,1} | {0,1} | neighbor 3 unvisited → recurse |
| `dfs(3)` | {0,1,3} | {0,1,3} | no neighbors → backtrack, clear `dfsVisited[3]` → {0,1} |
| *(back in `dfs(1)`)* | {0,1,3} | {0,1} | done with neighbors → backtrack, clear `dfsVisited[1]` → {0} |
| *(back in `dfs(0)`)* | {0,1,3} | {0} | neighbor 2 unvisited → recurse |
| `dfs(2)` | {0,1,2,3} | {0,2} | neighbor 3: `visited[3]` is true, but `dfsVisited[3]` is **false** (it was cleared on backtrack) → **not** a cycle, no action taken |
| *(back in `dfs(2)`)* | {0,1,2,3} | {0,2} | done with neighbors → backtrack, clear `dfsVisited[2]` → {0} |
| *(back in `dfs(0)`)* | {0,1,2,3} | {0} | done with neighbors → backtrack, clear `dfsVisited[0]` → {} |

No cycle is reported — `isCyclic` returns `false`, correctly, because by the time `dfs(2)` looks at node `3`, `3` has already finished and left the recursion stack, so it's not an ancestor of `2`. This is the whole reason the algorithm needs a separate `dfsVisited` set instead of reusing `visited`.

## Complexity

- Time: O(V + E)
- Space: O(V) for the `visited`/`dfsVisited` maps and recursion stack

## Note

As currently written, the file has two issues that would need fixing before it compiles/runs correctly (the dry runs above trace the *intended* algorithm, not this exact code):
- Line 6, `vector<>vector<int>> adj(V);`, is a syntax error (stray `<>`); it should read `vector<vector<int>> adj(V);`.
- The neighbor loop's `if(!visited[nbr]) if(dfs(...)) ... else if(...)` has no braces around the outer `if`, so the `else if` binds to the inner `if(dfs(...))` (dangling-else). As written, the cycle check `else if(visited[nbr] && dfsVisited[nbr])` can never be true, since it's only reached when `!visited[nbr]` already held. Wrapping the inner `if/else` in braces, or restructuring as `if (!visited[nbr]) { ... } else if (dfsVisited[nbr]) { ... }`, is needed for the algorithm above to actually run as described.
