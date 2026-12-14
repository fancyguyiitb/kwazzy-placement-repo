# Graph Theory — Cheat Sheet

Quick-revision map of everything in this folder. Each section links to the full write-up + code.
**Read order for revision:** Big Picture → Decision Tree → Master Table → skim the algorithm cards → Traps.

---

## 1. The Big Picture (Mind Map)

```
                                   GRAPHS
                                      │
        ┌──────────────┬──────────────┼──────────────┬─────────────────┐
        │              │              │              │                 │
    BASICS        TRAVERSAL      ORDERING      SHORTEST PATH      STRUCTURE
        │              │              │              │                 │
   adjacency        BFS (queue)   Topo Sort      unweighted → BFS    MST
     list           DFS (stack/   ├─ DFS         DAG → topo+relax    ├─ Prim  (grow tree)
   matrix                recursion)│  (post-order)Dijkstra (+ve wts) └─ Kruskal (sort edges
   directed vs                    └─ BFS/Kahn    Bellman-Ford              + DSU)
   undirected           │            (indegree)   (−ve wts, −ve cycle)      │
   weighted             │                │                            CONNECTIVITY
                        │                │                            ├─ Bridges     (tin/low)
                   CYCLE DETECTION       │                            ├─ Artic. Pts  (tin/low)
                   ├─ undirected: parent check                        └─ SCC/Kosaraju (2× DFS)
                   └─ directed:   recursion stack  OR  Kahn (size < V)
```

**The three "families" that explain almost everything:**

| Family | Core trick | Members |
|---|---|---|
| **Traversal order** | visit + mark; queue = level-by-level, stack/recursion = go deep | BFS, DFS, cycle detection, topo sort, unweighted SP |
| **Relaxation** | `dist[v] = min(dist[v], dist[u] + wt)`, repeated in the right order | DAG-SP, Dijkstra, Bellman-Ford, Prim |
| **`tin` / `low` (DFS timestamps)** | "can this subtree reach back above me without using my edge?" | Bridges, Articulation Points, (Kosaraju uses finish-times instead) |

```mermaid
mindmap
  root((Graphs))
    Basics
      Adjacency list
      Directed / Undirected
      Weighted
    Traversal
      BFS queue
      DFS recursion
    Ordering
      Topo DFS post-order
      Kahn indegree
      Cycle detection
    Shortest Path
      BFS unweighted
      DAG topo relax
      Dijkstra
      Bellman-Ford
    MST
      Prim
      Kruskal + DSU
    Connectivity
      Bridges
      Articulation Points
      SCC Kosaraju
```

---

## 2. Decision Tree — "Which algorithm do I use?"

```
NEED SHORTEST PATH?
│
├─ All edge weights equal / unweighted? ──────────────► BFS                      O(V+E)
│
├─ Graph is a DAG? ───────────────────────────────────► Topo sort + 1 relax pass O(V+E)
│
├─ All weights ≥ 0? ──────────────────────────────────► Dijkstra                 O((V+E) log V)
│
└─ Negative weights (or need −ve cycle detection)? ───► Bellman-Ford             O(V·E)


NEED TO CONNECT ALL NODES CHEAPLY (MST)?
│
├─ Dense graph / adjacency matrix feel? ──────────────► Prim                     O(V²) or O(E log V)
└─ Sparse graph / edge list given? ───────────────────► Kruskal + DSU            O(E log E)


NEED AN ORDER RESPECTING DEPENDENCIES?
│
└─ Topological Sort ──┬─ DFS post-order + reverse ────► O(V+E)
                      └─ Kahn (indegree 0 queue) ─────► O(V+E)   ← also detects cycles free


NEED TO KNOW IF A CYCLE EXISTS?
│
├─ Undirected ──┬─ DFS: visited nbr ≠ parent ─────────► O(V+E)
│               └─ BFS: same, parent tracked in queue ► O(V+E)
│
└─ Directed ────┬─ DFS: nbr in recursion stack (gray) ► O(V+E)
                └─ Kahn: topo order size < V ─────────► O(V+E)


NEED "WHAT BREAKS IF I REMOVE X"?
│
├─ Remove an EDGE → Bridges (Tarjan)   condition: low[child] >  tin[node]   O(V+E)
└─ Remove a VERTEX → Articulation Pts  condition: low[child] >= tin[node]   O(V+E)
                                       (+ root special case: children > 1)


NEED MUTUALLY-REACHABLE GROUPS (directed)?
│
└─ Strongly Connected Components ────────────────────► Kosaraju (2 DFS)      O(V+E)
```

---

## 3. Master Complexity Table

| # | Algorithm | Use case | Time | Space | Folder |
|---|---|---|---|---|---|
| 1 | **BFS** | level-order traversal, unweighted SP | O(V+E) | O(V) | [BFS algo](BFS%20algo/README.md) |
| 2 | **DFS** | deep traversal, base of most algos | O(V+E) | O(V) | [DFS algo](DFS%20algo/README.md) |
| 3 | **Cycle — undirected (DFS)** | parent-check back edge | O(V+E) | O(V) | [link](Cycle%20detection/Undirected%20graph/Using%20DFS/README.md) |
| 4 | **Cycle — undirected (BFS)** | same, queue-based | O(V+E) | O(V) | [link](Cycle%20detection/Undirected%20graph/Using%20BFS/README.md) |
| 5 | **Cycle — directed (DFS)** | recursion-stack (gray) check | O(V+E) | O(V) | [link](Cycle%20detection/Directed%20graph/Using%20DFS/README.md) |
| 6 | **Cycle — directed (Kahn)** | topo size < V | O(V+E) | O(V) | [link](Cycle%20detection/Directed%20graph/Using%20BFS/README.md) |
| 7 | **Topo sort (DFS)** | post-order + stack reverse | O(V+E) | O(V) | [link](Topological%20Sort%20%28V.%20Imp.%29/Using%20DFS/README.md) |
| 8 | **Topo sort (Kahn/BFS)** | peel indegree-0 layers | O(V+E) | O(V) | [link](Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/README.md) |
| 9 | **SP — unweighted** | BFS + parent reconstruction | O(V+E) | O(V) | [link](Shortest%20path%20in%20directed%20or%20undirected%20unweighted%20graph/README.md) |
| 10 | **SP — DAG** | topo order + single relax pass | O(V+E) | O(V+E) | [link](Shortest%20path%20in%20DAG/README.md) |
| 11 | **Dijkstra** | non-negative weights | O((V+E) log V) | O(V) | [link](Dijkstra's%20algo/README.md) |
| 12 | **Bellman-Ford** | negative weights, −ve cycle detect | O(V·E) | O(V) | [link](Bellman%20Ford%20algo/README.md) |
| 13 | **Prim** | MST, grow one tree | O(V²) / O(E log V) | O(V) | [link](Prim's%20algo/README.md) |
| 14 | **Kruskal** | MST, sort edges + DSU | O(E log E) | O(V) | [link](Kruskal's%20algo/README.md) |
| 15 | **DSU (Union-Find)** | connectivity queries / merges | ~O(α(n)) ≈ O(1) | O(V) | [link](Kruskal's%20algo/Disjoint%20set%20+%20path%20compression/README.md) |
| 16 | **Tarjan — Bridges** | critical edges | O(V+E) | O(V) | [link](Tarjan's%20Algo%20%28Bridges%20in%20graph%29/README.md) |
| 17 | **Articulation Points** | critical vertices | O(V+E) | O(V) | [link](Articulation%20Points%20in%20graph/README.md) |
| 18 | **Kosaraju — SCC** | strongly connected components | O(V+E) | O(V+E) | [link](Kosaraju's%20algo/README.md) |

> **Not in this folder yet:** Floyd-Warshall (all-pairs SP, O(V³)), Tarjan's *SCC* algorithm (1-pass alternative to Kosaraju), Bipartite check (2-coloring), Flood fill / islands, Network flow.

---

## 4. Foundations

### Representation
```
Edge list      [[u,v,w], ...]           ← what most problems hand you
Adjacency list vector<vector<int>> adj  ← what you almost always convert to   O(V+E) space
Adjacency mat  bool adj[V][V]           ← only for dense / O(1) edge lookups  O(V²) space
```

**The conversion you write every single time:**
```cpp
vector<vector<int>> adj(V);
for (auto &e : edges) {
    adj[e[0]].push_back(e[1]);
    adj[e[1]].push_back(e[0]);   // ← DELETE THIS LINE if the graph is DIRECTED
}
// weighted:  vector<vector<pair<int,int>>> adj(V);  adj[u].push_back({v, w});
```

### BFS vs DFS at a glance

```
        BFS  (queue, level by level)              DFS  (recursion, go deep first)
             ( 0 )                                     ( 0 )
            /     \                                   /
        ( 1 )     ( 2 )      ← level 1             ( 1 )        visit order: 0,1,3,4,2
        /   \                                      /   \        ("finish" order matters
    ( 3 )   ( 4 )            ← level 2         ( 3 )   ( 4 )     for topo sort & SCC)
    visit order: 0,1,2,3,4

    ✔ shortest path (unweighted)              ✔ cycle detection, topo sort,
    ✔ level/layer problems                      bridges, APs, SCC, backtracking
```

> **Always loop over all vertices** at the top level (`for i in 0..V-1: if (!vis[i]) dfs(i)`) — graphs can be **disconnected**. Forgetting this is the #1 silent bug.

---

## 5. Cycle Detection — 4 variants, one table

| Graph | Method | The check | Extra state |
|---|---|---|---|
| Undirected | DFS | visited neighbour **that isn't my parent** → cycle | `parent[]` |
| Undirected | BFS | same, parent carried alongside node in the queue | `parent[]` |
| Directed | DFS | neighbour is **still on the recursion stack** → cycle | `dfsVisited[]` (gray) |
| Directed | Kahn | `topoOrder.size() < V` → cycle | `indegree[]` |

### Why directed ≠ undirected (the key insight)

```
UNDIRECTED: revisiting a non-parent node    DIRECTED: revisiting ANY visited node
            always means a cycle                      does NOT mean a cycle

    0 ─── 1                                   0 ──► 1
     \   /        ← 2 sees 0 (visited,         \     │        ← 2 sees 3 (visited)
      \ /           not its parent) = CYCLE     ▼    ▼          but NO cycle —
       2                                        2 ──► 3         paths just converge
```

So directed graphs need the **3-colour / recursion-stack** idea:

```
WHITE  vis=0            never touched
GRAY   vis=1, onStack=1 currently being explored — an ANCESTOR of where I am now
BLACK  vis=1, onStack=0 fully explored, popped off the path — safe to meet again

    cycle  ⟺  DFS ever meets a GRAY node
```
```cpp
void dfs(int node) {
    vis[node] = onStack[node] = 1;
    for (int nbr : adj[node]) {
        if (!vis[nbr])        { if (dfs(nbr)) return true; }
        else if (onStack[nbr]) return true;      // ← GRAY = back edge = cycle
    }
    onStack[node] = 0;        // ← turn BLACK on the way out. DO NOT FORGET.
    return false;
}
```

---

## 6. Topological Sort — 2 ways

> Only defined for a **DAG**. `u → v` means `u` must come before `v`.

```
DFS version (post-order)                    Kahn's / BFS version (indegree)
────────────────────────                    ──────────────────────────────
push node AFTER all its children done       start: queue = all indegree-0 nodes
→ stack top = most "upstream"               pop → append to answer
pop everything → topological order          → decrement nbrs' indegree
                                            → push any that hit 0
"discovers the order BACKWARDS"             "discovers the order FORWARDS"
                                            FREE CYCLE CHECK: ans.size() < V
```

**Mental model for Kahn's — peeling an onion:**
```
indegree:  0:0  1:2  2:1  3:1        round 1: take {0}      → ans [0]
                                     round 2: take {2}      → ans [0,2]
    0 ──► 2 ──► 3                    round 3: take {3}      → ans [0,2,3]
    │           │                    round 4: take {1}      → ans [0,2,3,1]
    └────► 1 ◄──┘                    nothing stuck ⇒ DAG ⇒ no cycle
```

---

## 7. Shortest Paths — the four-way comparison

| | BFS | DAG relax | Dijkstra | Bellman-Ford |
|---|---|---|---|---|
| **Weights** | unweighted (all = 1) | any (incl. −ve) | **non-negative only** | any (incl. −ve) |
| **Requires** | — | **must be a DAG** | no −ve edges | — |
| **Order trick** | queue = distance layers | topological order | greedy: closest unfinalized first | brute force: relax all, V−1× |
| **Time** | O(V+E) | O(V+E) | O((V+E) log V) | O(V·E) |
| **Detects −ve cycle** | — | — | — | ✔ (extra pass) |

### Why each one's ordering is "safe"

```
BFS          first time you reach a node = fewest edges. Layers never lie.

DAG          in topological order, ALL predecessors of u are processed before u,
             so dist[u] is final the moment it's popped. One pass. Done.

Dijkstra     the closest unfinalized node can't be improved later —
             any detour goes through a node already ≥ as far, and weights are ≥ 0.
             ⚠ THIS BREAKS with negative edges (a detour could reduce the total).

Bellman-Ford makes no assumption. A shortest path has ≤ V−1 edges, so V−1 full
             relax sweeps must propagate it. A V-th improvement ⇒ NEGATIVE CYCLE.
```

### Dijkstra: set vs heap
```
set<{dist,node}>       eager deletion: erase old entry, insert new one → always exactly 1 entry/node
priority_queue         lazy deletion:  just push the new entry, and when popping
                       skip stale ones with:  if (d > dist[node]) continue;
```

---

## 8. Minimum Spanning Tree — Prim vs Kruskal

```
KRUSKAL  (global, edge-centric)              PRIM  (local, vertex-centric)
─────────────────────────────                ────────────────────────────
sort ALL edges by weight                     start from one vertex
take each edge if it joins 2                 repeatedly add the CHEAPEST edge
different components (DSU find)              crossing the tree's frontier
                                             (key[] = cheapest known attach cost)

   forest → forest → ... → one tree             one tree that keeps growing

O(E log E) — sort dominates                  O(V²) linear scan, O(E log V) with heap
best for SPARSE / edge-list input            best for DENSE graphs
```

**Both are greedy and both are correct because of the cut property:** the cheapest edge crossing any cut belongs to some MST. They always agree on total weight (edge sets may differ on ties).

### DSU (Union-Find) — the engine inside Kruskal
```cpp
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }  // path compression
void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (rank[a] < rank[b]) swap(a, b);
    parent[b] = a;
    if (rank[a] == rank[b]) rank[a]++;          // only ties raise the height
}
```
```
path compression:  a → b → c → root      becomes      a ──┐
                                                       b ──┼──► root
union by rank:     attach SHORT tree under TALL one    c ──┘
→ together: ~O(α(n)) ≈ O(1) per operation
```

---

## 9. The `tin` / `low` Family — Bridges & Articulation Points

**Same DFS, same two arrays, one character of difference in the condition.**

```
tin[u]  = discovery timestamp of u
low[u]  = earliest tin reachable from u's subtree using ≤ 1 back edge

tree edge  u → v :  after recursing,  low[u] = min(low[u], low[v])
back edge  u → v :                    low[u] = min(low[u], tin[v])   ← tin, NOT low!
```

```
        BRIDGE (remove an EDGE)                ARTICULATION POINT (remove a VERTEX)
        low[child] >  tin[node]                low[child] >= tin[node]     (non-root)
                                               children > 1                (root only)

   node ●                                 node ●
        │  ← cutting this edge                 │   ← deleting `node` itself also
   child ●    disconnects the subtree     child ●     removes it as a landing spot,
        ╎  a back edge landing exactly         ╎      so a back edge reaching only
        ╰─►● on `node` still saves it          ╰─►●   `node` no longer saves anything
           (so: strict >)                             (so: inclusive >=)
```

### Kosaraju (SCC) — different trick: finish times + transpose
```
PASS 1: DFS on G,  push each node when it FINISHES  → stack (latest finish on top)
PASS 2: reverse all edges (transpose Gᵀ)
PASS 3: pop stack; each unvisited pop → 1 DFS on Gᵀ = exactly 1 SCC. count++

why it works: condensation of SCCs is a DAG.
              latest finish time ⇒ node lives in a SOURCE SCC of that DAG.
              transposing makes that SCC a SINK ⇒ DFS cannot leak out of it.
```
```
   0 ──► 1 ──► 3 ──► 4          SCCs: {0,1,2}  {3}  {4}     count = 3
   ▲     │
   └──2──┘        (only 0,1,2 are mutually reachable)
```

---

## 10. Code Skeletons (copy-paste starters)

```cpp
// ---------- BFS ----------
queue<int> q; vector<int> vis(V,0);
q.push(src); vis[src]=1;
while(!q.empty()){ int u=q.front(); q.pop();
    for(int v: adj[u]) if(!vis[v]){ vis[v]=1; parent[v]=u; q.push(v); } }

// ---------- DFS ----------
void dfs(int u){ vis[u]=1; for(int v: adj[u]) if(!vis[v]) dfs(v); /* post-order work here */ }

// ---------- Kahn / topo + cycle check ----------
for(int u=0;u<V;u++) for(int v: adj[u]) indeg[v]++;
for(int i=0;i<V;i++) if(!indeg[i]) q.push(i);
while(!q.empty()){ int u=q.front(); q.pop(); ans.push_back(u);
    for(int v: adj[u]) if(--indeg[v]==0) q.push(v); }
if((int)ans.size()!=V) /* cycle exists */;

// ---------- Dijkstra ----------
priority_queue<pii, vector<pii>, greater<pii>> pq;   // {dist, node}
dist[src]=0; pq.push({0,src});
while(!pq.empty()){ auto [d,u]=pq.top(); pq.pop();
    if(d>dist[u]) continue;                          // stale entry
    for(auto [v,w]: adj[u]) if(d+w<dist[v]){ dist[v]=d+w; pq.push({dist[v],v}); } }

// ---------- Bellman-Ford ----------
dist[src]=0;
for(int i=1;i<=V-1;i++) for(auto &e: edges)
    if(dist[e[0]]!=INF && dist[e[0]]+e[2]<dist[e[1]]) dist[e[1]]=dist[e[0]]+e[2];
for(auto &e: edges)                                   // V-th pass ⇒ negative cycle
    if(dist[e[0]]!=INF && dist[e[0]]+e[2]<dist[e[1]]) return {-1};

// ---------- tin/low DFS (bridges & APs) ----------
void dfs(int u,int p){ vis[u]=1; tin[u]=low[u]=timer++;
    for(int v: adj[u]){
        if(v==p) continue;
        if(!vis[v]){ dfs(v,u); low[u]=min(low[u],low[v]);
                     if(low[v] >  tin[u]) /* u–v is a BRIDGE */;
                     if(low[v] >= tin[u] && p!=-1) isAP[u]=1; }
        else low[u]=min(low[u],tin[v]);               // back edge: tin, not low
    } }
```

---

## 11. Traps & Gotchas ⚠️

Collected from actual bugs found while writing these files — the highest-yield revision list here.

| # | Trap | Why it bites |
|---|---|---|
| 1 | **Forgetting the outer loop** over all vertices | Disconnected components never visited; cycles/bridges silently missed |
| 2 | **Not resetting `dfsVisited`/`onStack` on the way out** | Node stays "gray" forever → false cycles reported everywhere |
| 3 | **Back edge using `low[nbr]` instead of `tin[nbr]`** | `low[nbr]` isn't final while `nbr` is still on the stack → **real bridges get missed** |
| 4 | **`timer` never incremented** | All `tin`/`low` equal → every condition collapses, algorithm silently returns nothing |
| 5 | **Bridge `>` vs AP `>=`** | One character; swapping them gives wrong answers on exactly the tie cases |
| 6 | **Dangling `else` without braces** in the neighbour loop | `else if` binds to the inner `if` → cycle check becomes unreachable (this exact bug existed here) |
| 7 | **Using Dijkstra with negative weights** | Greedy finalization is invalid → wrong answers, no error raised. Use Bellman-Ford |
| 8 | **`nbr == parent` skip on a multigraph** | Parallel edges get skipped as "the edge I came from" → a non-bridge reported as a bridge |
| 9 | **Undirected edges added only one way** (or directed added both ways) | Wrong graph entirely. Check the `adj[v].push_back(u)` line first when debugging |
| 10 | **Forgetting Kahn's cycle check** (`ans.size() != V`) | Silently returns a partial "topological order" for a cyclic graph |
| 11 | **`INT_MAX + weight` overflow** in relaxation | Always guard with `if (dist[u] != INF)` before adding |
| 12 | **Base row of a DP/dist table left uninitialized** | Works "by luck" only when the sentinel happens to lose the `min`/`max` |

---

## 12. Folder Index

| Topic | Code | Notes |
|---|---|---|
| Graph basics & construction | [create_graph.cpp](Basics/create_graph.cpp) | [README](Basics/README.md) |
| BFS traversal | [bfs.cpp](BFS%20algo/bfs.cpp) | [README](BFS%20algo/README.md) |
| DFS traversal | [dfs.cpp](DFS%20algo/dfs.cpp) | [README](DFS%20algo/README.md) |
| Cycle detection (overview) | — | [readme](Cycle%20detection/readme.md) |
| ↳ undirected, DFS | [cycle_dfs_undirected.cpp](Cycle%20detection/Undirected%20graph/Using%20DFS/cycle_dfs_undirected.cpp) | [README](Cycle%20detection/Undirected%20graph/Using%20DFS/README.md) |
| ↳ undirected, BFS | [cycle_bfs_undirected.cpp](Cycle%20detection/Undirected%20graph/Using%20BFS/cycle_bfs_undirected.cpp) | [README](Cycle%20detection/Undirected%20graph/Using%20BFS/README.md) |
| ↳ directed, DFS | [cycle_dfs_directed.cpp](Cycle%20detection/Directed%20graph/Using%20DFS/cycle_dfs_directed.cpp) | [README](Cycle%20detection/Directed%20graph/Using%20DFS/README.md) |
| ↳ directed, Kahn | [cycle_bfs_directed.cpp](Cycle%20detection/Directed%20graph/Using%20BFS/cycle_bfs_directed.cpp) | [README](Cycle%20detection/Directed%20graph/Using%20BFS/README.md) |
| Topological sort (DFS) | [topological_sort_using_dfs.cpp](Topological%20Sort%20%28V.%20Imp.%29/Using%20DFS/topological_sort_using_dfs.cpp) | [README](Topological%20Sort%20%28V.%20Imp.%29/Using%20DFS/README.md) |
| Topological sort (Kahn) | [topological_sort_using_bfs.cpp](Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/topological_sort_using_bfs.cpp) | [README](Topological%20Sort%20%28V.%20Imp.%29/Using%20BFS/README.md) |
| Shortest path, unweighted | [shortest_path_undirected_graph.cpp](Shortest%20path%20in%20directed%20or%20undirected%20unweighted%20graph/shortest_path_undirected_graph.cpp) | [README](Shortest%20path%20in%20directed%20or%20undirected%20unweighted%20graph/README.md) |
| Shortest path, DAG | [shortest_path_in_DAG.cpp](Shortest%20path%20in%20DAG/shortest_path_in_DAG.cpp) | [README](Shortest%20path%20in%20DAG/README.md) |
| Dijkstra | [dijkstras_algo.cpp](Dijkstra's%20algo/dijkstras_algo.cpp) | [README](Dijkstra's%20algo/README.md) |
| Bellman-Ford | [bellman_ford_algo.cpp](Bellman%20Ford%20algo/bellman_ford_algo.cpp) | [README](Bellman%20Ford%20algo/README.md) |
| Prim's MST | [prims_algo.cpp](Prim's%20algo/prims_algo.cpp) | [README](Prim's%20algo/README.md) |
| Kruskal's MST | [kruskal_algo.cpp](Kruskal's%20algo/kruskal_algo.cpp) | [README](Kruskal's%20algo/README.md) |
| ↳ DSU + path compression | [disjoint_set_path_compression.cpp](Kruskal's%20algo/Disjoint%20set%20+%20path%20compression/disjoint_set_path_compression.cpp) | [README](Kruskal's%20algo/Disjoint%20set%20+%20path%20compression/README.md) |
| Bridges (Tarjan) | [tarjans_algo.cpp](Tarjan's%20Algo%20%28Bridges%20in%20graph%29/tarjans_algo.cpp) | [README](Tarjan's%20Algo%20%28Bridges%20in%20graph%29/README.md) |
| Articulation points | [articulation_points.cpp](Articulation%20Points%20in%20graph/articulation_points.cpp) | [README](Articulation%20Points%20in%20graph/README.md) |
| SCC (Kosaraju) | [kosaraju_algo.cpp](Kosaraju's%20algo/kosaraju_algo.cpp) | [README](Kosaraju's%20algo/README.md) |

---

## 13. 60-Second Recall Drill

Cover the right column and answer from memory:

| Prompt | Answer |
|---|---|
| Unweighted shortest path? | BFS, O(V+E) |
| Shortest path on a DAG? | Topo sort + one relaxation pass, O(V+E) |
| Negative weights? | Bellman-Ford, O(V·E) |
| Why does Dijkstra break on negative edges? | Greedy finalization assumes detours can't shorten a path |
| Directed cycle check, two ways? | DFS recursion stack (gray node); Kahn's `size < V` |
| Undirected cycle check? | Visited neighbour that isn't the parent |
| Topo sort via DFS — when do you push? | On the way **out** (post-order), then reverse/pop stack |
| Bridge condition? | `low[child] > tin[node]` |
| Articulation point conditions? | non-root: `low[child] >= tin[node]`; root: `children > 1` |
| Back edge low-update uses…? | `tin[nbr]` — never `low[nbr]` |
| MST from an edge list? | Kruskal (sort + DSU), O(E log E) |
| MST on a dense graph? | Prim, O(V²) |
| DSU's two optimizations? | Path compression + union by rank → ~O(1) |
| Kosaraju's two passes? | Finish-time DFS on G, then DFS on Gᵀ in decreasing finish order |
| Number of edges in any MST / spanning tree? | Exactly V−1 |
