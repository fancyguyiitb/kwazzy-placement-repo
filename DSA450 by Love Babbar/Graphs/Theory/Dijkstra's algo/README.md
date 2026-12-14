# Dijkstra's Algorithm

Computes the shortest distance from a source vertex `src` to every vertex in a weighted, undirected graph with **non-negative** edge weights, given as a list of `[u, v, weight]` edges. Two interchangeable implementations are provided — an ordered-`set`-based version and a min-heap-based version — both computing identical results.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> dijkstra(int V, vector<vector<int>> &edges, int src)` | Builds a weighted adjacency list (undirected — each edge added both ways), then delegates to `dijkstraUsingSet` (the currently active choice; `dijkstraUsingHeap` is available and equivalent, commented out on line 22). |
| `vector<int> dijkstraUsingSet(int V, vector<vector<pair<int,int>>> &adj, int src)` | Dijkstra using an ordered `set<pair<int,int>>` of `{distance, node}` as the priority structure, with **eager** removal of stale entries. |
| `vector<int> dijkstraUsingHeap(int V, vector<vector<pair<int,int>>> &adj, int src)` | Dijkstra using a `priority_queue` (min-heap) of `{distance, node}`, with **lazy** skipping of stale entries instead of removing them. |

## Intuition

Dijkstra's algorithm is a greedy shortest-path algorithm built on one key fact: once you pick the unfinalized node with the smallest known tentative distance and finalize it, that distance is guaranteed to be its true shortest distance — no other path could possibly beat it, because any other path to that node would have to pass through some other unfinalized node, which (by the selection rule) already has a distance greater than or equal to the one just picked, and edge weights are non-negative so detouring through it can only add more distance. This is the same "greedy choice is safe" property that fails the moment negative weights are allowed (a detour could then *reduce* total distance, which is why Bellman-Ford exists for that case).

The algorithm repeatedly: pick the unfinalized node with the smallest tentative distance, "relax" all of its edges (try to improve neighbors' tentative distances through it), and mark it finalized. Both implementations here differ only in *how* "smallest tentative distance, please" is answered efficiently:
- **Set version**: keeps a `set<pair<int,int>>`, ordered by `(distance, node)`, holding exactly one live entry per node. Whenever a shorter distance to a node is found, the old `(oldDist, node)` entry is explicitly erased and a fresh `(newDist, node)` is inserted — so the set only ever contains up-to-date entries, and `*st.begin()` is always the true current minimum.
- **Heap version**: a `priority_queue` has no efficient way to remove an arbitrary element, so instead of erasing a stale `(oldDist, node)` entry when a better distance is found, it just pushes a *new* `(newDist, node)` on top and leaves the old one in the heap. When that stale entry is eventually popped, the `currNodeDist > dist[currNode]` check on line 110 recognizes it's outdated (a better distance was already recorded) and skips it — "lazy deletion" instead of eager removal.

Both approaches visit/relax each node's edges the same number of effective times; the heap version can just have a few extra stale entries sitting in it that get discarded for free when popped.

## How it works (both implementations share this shape)

1. Initialize `dist[v] = INT_MAX` for all `v`, except `dist[src] = 0`.
2. Seed the priority structure with `{0, src}`.
3. While the structure is non-empty, pop the entry with the smallest distance, `(currNodeDist, currNode)`:
   - **Heap only**: if `currNodeDist > dist[currNode]`, this entry is stale (a shorter distance was already found) — skip it.
   - For every neighbor `(adjNode, edgeWt)` of `currNode`: if `currNodeDist + edgeWt < dist[adjNode]`, a shorter path to `adjNode` has been found — update `dist[adjNode]` and push/insert the new `(dist[adjNode], adjNode)` entry (the **set** version additionally erases `adjNode`'s previous entry first, since the set holds only one entry per node).
4. Once the structure empties, `dist` holds the shortest distance from `src` to every vertex (`INT_MAX` for unreachable vertices — note, unlike the [Shortest Path in a DAG](../Shortest%20path%20in%20DAG/README.md) solution, these are **not** converted to `-1` here).

## Dry run (`dijkstraUsingSet`)

Edges: `[[0,1,4],[0,2,1],[1,2,2],[1,3,1],[2,3,5],[3,4,3]]`, `V = 5`, `src = 0`

```
      4
  0 ----- 1
  |  \   /|  \1
 1|   \2/ |    3
  |   / \ |   /
  2 -----  3 -- 4
      5
```

Adjacency list (undirected): `0:[(1,4),(2,1)]`, `1:[(0,4),(2,2),(3,1)]`, `2:[(0,1),(1,2),(3,5)]`, `3:[(1,1),(2,5),(4,3)]`, `4:[(3,3)]`

| Pop `(dist, node)` | `dist[]` before | Relax neighbors | `dist[]` after | Set contents after |
|---|---|---|---|---|
| `(0, 0)` | `[0,∞,∞,∞,∞]` | `1`: `0+4=4 < ∞` → update; `2`: `0+1=1 < ∞` → update | `[0,4,1,∞,∞]` | `{(4,1), (1,2)}` |
| `(1, 2)` | `[0,4,1,∞,∞]` | `0`: `1+1=2 ≮ 0`; `1`: `1+2=3 < 4` → erase `(4,1)`, insert `(3,1)`; `3`: `1+5=6 < ∞` → update | `[0,3,1,6,∞]` | `{(3,1), (6,3)}` |
| `(3, 1)` | `[0,3,1,6,∞]` | `0`: no; `2`: `3+2=5 ≮ 1`; `3`: `3+1=4 < 6` → erase `(6,3)`, insert `(4,3)` | `[0,3,1,4,∞]` | `{(4,3)}` |
| `(4, 3)` | `[0,3,1,4,∞]` | `1`: no; `2`: no; `4`: `4+3=7 < ∞` → update | `[0,3,1,4,7]` | `{(7,4)}` |
| `(7, 4)` | `[0,3,1,4,7]` | `3`: `7+3=10 ≮ 4` | `[0,3,1,4,7]` | `{}` |

Set empties. Final `dist = [0, 3, 1, 4, 7]` — note vertex `1`'s shortest distance is `3` via `0→2→1` (`1+2`), not the direct edge `0→1` weight `4`; this is exactly the kind of correction Dijkstra's relaxation step exists to make.

## Complexity

- **Set version**: Time O((V + E) log V) — each of up to `E` relaxations does an O(log V) erase + O(log V) insert; Space O(V) for `dist` and O(V) for the set
- **Heap version**: Time O((V + E) log V) — same asymptotic bound, slightly more constant-factor work from stale entries sitting in the heap until popped and discarded; Space O(V) for `dist` and up to O(E) for the heap (due to stale duplicate entries)
- Both: O(V + E) for building the adjacency list
