# Tarjan's Algorithm (Articulation Points)

Finds all **articulation points (cut vertices)** in an undirected graph using DFS and Tarjan's algorithm. An articulation point is a vertex whose removal increases the number of connected components of the graph.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> articulationPoints(int V, vector<vector<int>>& edges)` | Builds the undirected adjacency list, runs Tarjan's DFS from every unvisited vertex, and returns all articulation points. Returns `{-1}` if there are none. |
| `void dfs(...)` | Performs DFS while calculating discovery time (`tin`) and lowest reachable discovery time (`low`) for every vertex. |

## Intuition

An articulation point is a **critical connection point**. If removing a vertex disconnects some part of the graph from the rest, that vertex is an articulation point.

Tarjan's algorithm maintains two values for every vertex:

- **`tin[v]`** — the time at which vertex `v` was first discovered during DFS.
- **`low[v]`** — the earliest discovery time reachable from `v` or its DFS subtree using tree edges and at most one back edge.

For a DFS tree edge `node -> child`, if:

```text
low[child] >= tin[node]
```

then the child's subtree cannot reach any ancestor of `node` without going through `node`. Removing `node` therefore disconnects that subtree, making `node` an articulation point.

The DFS root is special: it is an articulation point only if it has **more than one DFS child**.

## How it works

1. Build an undirected adjacency list.
2. Initialize `vis`, `tin`, `low`, and `isAP`.
3. Start DFS from every unvisited vertex because the graph may be disconnected.
4. On visiting `node`:

```cpp
vis[node] = 1;
tin[node] = low[node] = timer++;
```

5. For every neighbor:
   - Skip the parent.
   - If unvisited, recursively DFS and update `low[node]`.
   - If visited, treat it as a back edge and update using `tin[neighbor]`.
6. For a non-root node:

```cpp
if(parent != -1 && low[child] >= tin[node])
    isAP[node] = 1;
```

7. For a root:

```cpp
if(parent == -1 && children > 1)
    isAP[node] = 1;
```

8. Collect all vertices marked as articulation points.

## Tarjan's Core Logic

For a tree edge:

```cpp
dfs(child);

low[node] = min(low[node], low[child]);
```

For a back edge:

```cpp
low[node] = min(low[node], tin[neighbor]);
```

The important distinction is:

```text
Tree edge:
    low[node] <- low[child]

Back edge:
    low[node] <- tin[neighbor]
```

The articulation-point condition is:

```cpp
low[child] >= tin[node]
```

## Dry run

Consider:

```text
Edges:
[[0,1],
 [1,2],
 [2,3],
 [1,3],
 [1,4]]
```

Graph:

```text
        0
        |
        1
       / \
      2---3
      |
      4
```

DFS:

```text
0 -> 1 -> 2 -> 3
    |
    -> 4
```

Discovery times:

```text
tin[0] = 0
tin[1] = 1
tin[2] = 2
tin[3] = 3
tin[4] = 4
```

The edge `3 -> 1` is a back edge, so the subtree containing `2` and `3` can reach `1`.

Thus:

```text
low[2] = 1
low[3] = 1
```

For node `1`:

```text
low[2] >= tin[1]
1 >= 1
```

is true.

The subtree cannot reach `0` without passing through `1`, so removing `1` disconnects it.

Node `4` also satisfies:

```text
low[4] >= tin[1]
4 >= 1
```

Therefore `1` is an articulation point.

Node `0` has only one DFS child, so it is not an articulation point.

Final answer:

```text
[1]
```

## Why `>=` instead of `>`?

This is one of the key differences from bridges.

### Bridge

```cpp
low[child] > tin[node]
```

The child cannot reach `node` or anything above it through a back edge.

### Articulation point

```cpp
low[child] >= tin[node]
```

The child may be able to reach `node` itself, but it cannot reach **above** `node`. Removing `node` therefore still disconnects the child's subtree.

So remember:

```text
Bridge:
    low[child] > tin[node]

Articulation Point:
    low[child] >= tin[node]
```

## Code

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:

    int timer = 0;

    void dfs(int node, int parent,
             vector<vector<int>>& adj,
             vector<int>& vis,
             vector<int>& tin,
             vector<int>& low,
             vector<int>& isAP) {

        vis[node] = 1;
        tin[node] = low[node] = timer++;

        int children = 0;

        for(int nbr : adj[node]) {

            if(nbr == parent)
                continue;

            if(!vis[nbr]) {

                children++;

                dfs(nbr, node, adj, vis, tin, low, isAP);

                low[node] = min(low[node], low[nbr]);

                if(parent != -1 && low[nbr] >= tin[node])
                    isAP[node] = 1;
            }
            else {
                low[node] = min(low[node], tin[nbr]);
            }
        }

        if(parent == -1 && children > 1)
            isAP[node] = 1;
    }

    vector<int> articulationPoints(int V, vector<vector<int>>& edges) {

        vector<vector<int>> adj(V);

        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(V, 0);
        vector<int> tin(V);
        vector<int> low(V);
        vector<int> isAP(V, 0);

        timer = 0;

        for(int i = 0; i < V; i++) {
            if(!vis[i])
                dfs(i, -1, adj, vis, tin, low, isAP);
        }

        vector<int> ans;

        for(int i = 0; i < V; i++) {
            if(isAP[i])
                ans.push_back(i);
        }

        if(ans.empty())
            return {-1};

        return ans;
    }
};
```

## Complexity

- **Time:** `O(V + E)` — every vertex and edge is processed a constant number of times.
- **Space:** `O(V + E)` — adjacency list plus DFS/auxiliary arrays and recursion stack.

## Pattern to remember

```text
DFS

tin[node] = low[node] = timer++

for every neighbour:

    if neighbour is parent:
        continue

    if neighbour is unvisited:

        DFS(neighbour)

        low[node] = min(low[node], low[neighbour])

        if node is NOT root
           and low[neighbour] >= tin[node]:
                node is an articulation point

    else:

        low[node] = min(low[node], tin[neighbour])

if node is root
   and DFS children > 1:
        node is an articulation point
```

**Core idea:** If a child's subtree cannot reach above the current node through a back edge, removing the current node disconnects that subtree.
