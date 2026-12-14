# Bellman-Ford Algorithm

Computes the shortest distance from a source vertex `src` to every vertex in a weighted, directed graph — one that, unlike [Dijkstra's algorithm](../Dijkstra's%20algo/README.md), **allows negative edge weights** — by relaxing every edge `V-1` times, then detecting negative-weight cycles with one extra pass. Unreachable vertices are reported as `1e8` (the problem's "infinity" sentinel); if a negative cycle is detected, `{-1}` is returned instead of a distance array.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src)` | Initializes `dist[src] = 0` and everything else to `1e8`, relaxes every edge `V-1` times (plus one redundant extra pass — see Note), then runs one more relaxation sweep purely to check whether any distance could still improve; if so, a negative cycle exists and `{-1}` is returned. |

## Intuition

**Why `V-1` relaxations are enough:** any shortest path in a graph with `V` vertices visits at most `V-1` edges (a simple path can't repeat a vertex, so it has at most `V-1` edges). Each full pass over all edges is guaranteed to correctly finalize the shortest distance to at least one more vertex along its shortest path, in the worst case ordering of edges — so after `V-1` passes, every shortest path (up to `V-1` edges long) has been fully "walked" by some sequence of relaxations, and every `dist[]` value is final, **provided there's no negative cycle**.

**Why Dijkstra can't handle negative weights but Bellman-Ford can:** Dijkstra finalizes a vertex's distance the moment it's popped as the current minimum, assuming no future edge could ever improve it — an assumption that only holds when all weights are non-negative (see the [Dijkstra README](../Dijkstra's%20algo/README.md)'s intuition section). Bellman-Ford makes no such assumption: it simply keeps re-relaxing every edge, `V-1` times over, letting improvements propagate however many "hops" they need to, regardless of edge sign.

**Negative cycle detection is a natural byproduct:** if the graph has no negative cycle, `dist[]` is guaranteed to have converged (no further improvements possible) after `V-1` passes. So running the *exact same relaxation check* one more time afterward and finding that some `dist[v]` **could still improve** is proof that no finite shortest path exists — a negative cycle must be reachable and pulling the distance down indefinitely. That's exactly the "one more time" pass on lines 25–32: it doesn't update `dist[]` at all, it just checks whether an update *would* happen, and if so, reports `{-1}`.

## How it works

1. Initialize `dist[v] = 1e8` for all `v` (the problem's convention for "unreached"/infinity), except `dist[src] = 0`.
2. Repeat `V` times (see Note on this being one pass more than strictly necessary): for every edge `(u, v, wt)`, if `u` has been reached (`dist[u] != 1e8`) and going through it improves `v`'s distance (`dist[u] + wt < dist[v]`), update `dist[v] = dist[u] + wt`.
3. Run the identical check **one more time**, over all edges, but this time only checking — never updating. If any edge could still relax (`dist[u] + wt < dist[v]`), that's proof of a negative cycle reachable from `src` — return `{-1}` immediately.
4. Otherwise, `dist[]` has fully converged — return it.

## Dry run

Edges: `[[0,1,5],[1,2,-3],[2,3,2],[0,3,10]]`, `V = 4`, `src = 0` (includes a negative edge weight, `1 → 2` costing `-3`)

```
0 --5--> 1 --(-3)--> 2 --2--> 3
|                              ^
+--------------10--------------+
```

Initial: `dist = [0, 1e8, 1e8, 1e8]`

**Pass 1** (relaxing edges in the order given):

| Edge `(u,v,wt)` | Check | Update |
|---|---|---|
| `(0,1,5)` | `dist[0]+5 = 5 < 1e8` | `dist[1] = 5` |
| `(1,2,-3)` | `dist[1]-3 = 2 < 1e8` | `dist[2] = 2` |
| `(2,3,2)` | `dist[2]+2 = 4 < 1e8` | `dist[3] = 4` |
| `(0,3,10)` | `dist[0]+10 = 10 < 4`? no | — |

`dist = [0, 5, 2, 4]` after pass 1. Because this particular edge list happens to be given in an order that matches the graph's natural dependency chain (`0 → 1 → 2 → 3`), every distance is already final after just one pass — but Bellman-Ford can't assume the input will be this convenient in general, which is exactly why it always runs `V-1` (here, effectively `V`) full passes regardless: **passes 2 through 4** each re-check all four edges and find no further improvement (e.g. `dist[1]+(-3) = 2 < dist[2]=2`? no — already equal, not strictly less), so `dist` stays `[0, 5, 2, 4]`.

**Negative-cycle check pass**: same four edges, same checks, no improvement found anywhere → no negative cycle. Returns `dist = [0, 5, 2, 4]`.

This confirms the negative edge weight was used correctly: the path `0 → 1 → 2 → 3` costs `5 + (-3) + 2 = 4`, beating the direct edge `0 → 3` (cost `10`) — exactly the kind of improving-through-a-negative-edge scenario Dijkstra would get wrong by finalizing `dist[3] = 10` too early (if it even queued `3` before fully exploring `1 → 2`) but Bellman-Ford handles correctly by design.

## Complexity

- Time: O(V · E) — `V` passes (as written; `V-1` is the theoretical minimum), each scanning all `E` edges, plus one more O(E) pass for the negative-cycle check
- Space: O(V) for `dist`

## Note

The outer loop runs `for(int i = 1; i <= n; i++)`, i.e. `V` full relaxation passes rather than the theoretically sufficient `V-1` — one harmless extra O(E) pass that can never find a new improvement (since `V-1` passes already guarantee convergence in the absence of a negative cycle), but doesn't affect correctness, just adds a small constant amount of redundant work.
