# Disjoint Set (Union-Find) with Path Compression + Union by Rank

Standalone Disjoint Set Union (DSU) data structure — `makeSet`/`findParent`/`unionSet` — the same building block used by [Kruskal's algorithm](../README.md) to track connected components, isolated here as its own topic, plus a `minimumSpanningTree` stub intended to use it.

## Class: `Solution`

| Member | Description |
|---|---|
| `void makeSet(vector<int> &parent, vector<int> &rank, int n)` | Initializes each of the `n` nodes as its own component: `parent[i] = i`, all ranks `0`. |
| `int findParent(int node, vector<int>& parent)` | Finds the representative (root) of `node`'s component. Applies **path compression**: as the recursion unwinds, every node visited on the way up gets `parent[node]` rewritten directly to the root, so future lookups for those nodes are effectively O(1). |
| `void unionSet(int u, int v, vector<int> &parent, vector<int> &rank)` | Merges the components containing `u` and `v` by root. Applies **union by rank**: the root with the smaller `rank` (an upper-bound estimate of tree height) is attached under the root with the larger `rank`; on a tie, either can become the parent, but the new root's rank must be incremented. |
| `int minimumSpanningTree(vector<vector<int>> &edges, int n)` | Stub — sets up `parent`/`rank` via `makeSet` but does not yet run Kruskal's edge-scanning loop or return a value. See [kruskal_algo.cpp](../kruskal_algo.cpp) for the completed version. |

## Intuition

A Disjoint Set Union structure answers two questions efficiently, for a collection of elements grouped into disjoint sets (components): "which set is `x` in?" (`findParent`) and "merge the sets containing `x` and `y`" (`unionSet`). Naively, both could take O(n) per call in the worst case (e.g. a long chain of parent pointers). Two independent optimizations fix this:

- **Path compression** (in `findParent`): once the root of `node`'s tree is found, there's no reason to leave every ancestor along that path still pointing at its old, possibly-distant parent — rewrite them all to point straight at the root. The next `findParent` call for any of those nodes then terminates in one step instead of retracing the whole chain.
- **Union by rank** (in `unionSet`): when merging two trees, attaching the shorter one underneath the taller one keeps the combined tree's height from growing unnecessarily — attaching the taller one under the shorter one instead would make every node in the (formerly) taller tree one step further from the root, for no benefit. Only when both trees are equally tall does the height actually increase (by 1), which is why `rank[u]++` only happens in the tie-breaking `else` branch.

Together, these two tricks bring `findParent`/`unionSet` down to amortized nearly-O(1) (inverse-Ackermann) time each, which is what makes this data structure the standard choice for Kruskal's MST algorithm and for online connectivity queries in general.

## How it works

1. `makeSet(parent, rank, n)` starts every node as a singleton component: `parent[i] = i` for all `i`, with implicit rank `0` (from the caller's `vector<int> rank(n, 0)`).
2. `findParent(node, parent)` walks up the `parent` chain until it reaches a node that is its own parent (the root), then — while unwinding the recursion — sets `parent[node] = <root>` directly for every node visited along the way (`return parent[node] = findParent(parent[node], parent);`), flattening future lookups.
3. `unionSet(u, v, parent, rank)` first resolves `u` and `v` to their current roots via `findParent`, then:
   - If one root's rank is strictly smaller, that root is attached under the other (`parent[smaller] = larger`).
   - If ranks are equal, either root can become the parent (the code picks `v`'s root becoming a child of `u`'s root), and the new root's rank is incremented by 1, since the merged tree's height may now be one greater.

## Complexity

- `findParent`: amortized O(α(n)) with path compression (α = inverse Ackermann, effectively constant)
- `unionSet`: amortized O(α(n)) — dominated by its two `findParent` calls
- `makeSet`: O(n)

## Note

This file does not compile as written, and `minimumSpanningTree` is incomplete:
- [disjoint_set_path_compression.cpp:26](disjoint_set_path_compression.cpp#L26) and [:29](disjoint_set_path_compression.cpp#L29) — `parent[u] = v` and `parent[v] = u` are missing terminating semicolons.
- [disjoint_set_path_compression.cpp:38-41](disjoint_set_path_compression.cpp#L38-L41) — `minimumSpanningTree` declares `parent`/`rank` and calls nothing else; it never sorts `edges`, never scans them with `findParent`/`unionSet`, and has no `return` statement despite a non-`void` return type. The sibling [kruskal_algo.cpp](../kruskal_algo.cpp) in the parent directory is the completed version of this same logic, with the edge-sorting and greedy union loop filled in.
