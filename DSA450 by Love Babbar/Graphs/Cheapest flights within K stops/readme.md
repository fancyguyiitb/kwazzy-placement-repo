# Cheapest Flights Within K Stops

## Problem

Given `n` cities (`0..n-1`), a list of directed `flights[i] = [u, v, wt]` (a flight from `u` to `v` costing `wt`), a `src`, a `dst`, and an integer `k`, find the **cheapest price** from `src` to `dst` using **at most `k` stops** (i.e. at most `k+1` flights). Return `-1` if there's no such route.

Examples:

```text
n=3, flights=[[0,1,100],[1,2,100],[0,2,500]], src=0, dst=2, k=1 → 200   (0→1→2)
n=3, flights=[[0,1,100],[1,2,100],[0,2,500]], src=0, dst=2, k=0 → 500   (only 0→2 allowed, no stops)
```

---

## Intuition

This is a shortest-path problem with an added constraint on **path length** (number of intermediate stops), so plain Dijkstra doesn't directly apply — a cheaper path that uses too many stops must be rejected in favor of a pricier one that fits the stop budget. The natural state is `(node, stopsRemaining)`: "minimum cost to reach `dst` starting from `node`, allowed to take at most `stopsRemaining` more stops." Taking one flight `node → nextNode` consumes one stop, so it recurses into `(nextNode, stopsRemaining - 1)`.

---

## Approach

**Recursive brute force — `solveRec(n, adj, src, dest, k)`:**

1. Base case: `src == dest` → `0` (already there, no more cost needed) — checked *before* the stops check, so arriving exactly on the last allowed flight is still valid.
2. Base case: `k < 0` → `INT_MAX` (no stops left and not at the destination — unreachable via this path).
3. Otherwise, try every outgoing flight from `src`: `nextNodeCost + solveRec(n, adj, nextNode, dest, k-1)`, skipping any branch that returns `INT_MAX`, and take the `min`.

**Memoization — `solveMem(n, adj, src, dest, k, dp)`:** same recursion, caching `dp[src][k]` (expects `dp` pre-filled with `-1`).

**Tabulation — `solveTab(n, flights, src, dst, k)`:**

Building this bottom-up needs care: the recursive state `s` (stops remaining) can go as low as `-1` before hitting the `k < 0` base case, so a plain `dp[node][s]` table can't represent that row with a non-negative index. The fix is a **+1 index shift**: `dp[node][s + 1]` stores the answer for "`s` stops remaining," so `s = -1` lands at index `0`.

1. `dp[node][s+1]` = min cost from `node` to `dst` using at most `s` more stops, for `s` from `-1` to `k`.
2. Fill in increasing order of `s` (so `dp[.][s]`'s dependency on `dp[.][s-1]` is always already computed):
   - `s = -1` row (index `0`): `dp[node][0] = 0` if `node == dst`, else `INT_MAX` (matches the recursive base cases, checked in the same order).
   - `s ≥ 0`: `dp[node][s+1] = 0` if `node == dst`; otherwise, for every outgoing flight `node → nextNode`, look up `dp[nextNode][s]` (which is `dp[nextNode]` at "`s-1` stops remaining," already computed in the previous outer-loop pass) and take `min` of `cost + dp[nextNode][s]` over all flights, skipping unreachable (`INT_MAX`) neighbors.
3. Return `dp[src][k+1]`.

**`findCheapestPrice`** just calls `solveTab` and converts a remaining `INT_MAX` into `-1`.

---

## Code

```cpp
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        int ans = solveTab(n, flights, src, dst, k);

        return ans == INT_MAX ? -1 : ans;
    }

    int solveTab(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        unordered_map<int, list<pair<int, int>>> adj;
        for(int i=0; i < flights.size(); i++) {
            int u = flights[i][0];
            int v = flights[i][1];
            int wt = flights[i][2];

            adj[u].push_back({v, wt});
        }

        // dp[node][s+1] mirrors solveMem(node, dst, s, ...): min cost from node to dst using at most
        // s more stops. s ranges from -1 (no edges left to take) to k, so we shift every index by +1
        // to store the s = -1 base row (index 0) without needing negative array indices.
        vector<vector<int>> dp(n, vector<int>(k + 2, INT_MAX));

        // Build up from s = -1 (fewest stops allowed) to s = k (most stops allowed), same order the
        // recursive version needs its subproblems solved in: dp[.][s] depends only on dp[.][s-1].
        for(int s = -1; s <= k; s++) {
            for(int node = 0; node < n; node++) {
                //if we arrived at destination, cost is 0 regardless of stops remaining
                if(node == dst) {
                    dp[node][s + 1] = 0;
                    continue;
                }
                //base case: no stops left and we're not already at dst -> unreachable from here
                if(s < 0) {
                    dp[node][s + 1] = INT_MAX;
                    continue;
                }
                //otherwise, we need to consider all outgoing flights
                int best = INT_MAX;
                for(auto nbr : adj[node]) {
                    int nextNode = nbr.first;
                    int nextNodeCost = nbr.second;

                    // dp[nextNode][s] holds the already-computed answer for "s - 1 stops remaining"
                    // (shifted by the +1 offset), i.e. the previous outer-loop iteration's row
                    int remaining = dp[nextNode][s];

                    if(remaining != INT_MAX)
                        best = min(best, nextNodeCost + remaining);
                }
                dp[node][s + 1] = best;
            }
        }

        return dp[src][k + 1];
    }

    int solveMem(int n, unordered_map<int, list<pair<int, int>>> &adj, int src, int dest, int k, vector<vector<int>> &dp) {
        //base case
        if(src == dest)
            return 0;

        if(k < 0)
            return INT_MAX;

        if(dp[src][k] != -1)
            return dp[src][k];

        int ans = INT_MAX;

        //try every flight starting from src
        for(auto nbr : adj[src]) {
            int nextNode = nbr.first;
            int nextNodeCost = nbr.second;

            int remaining = solveMem(n, adj, nextNode, dest, k-1, dp);

            if(remaining != INT_MAX)
                ans = min(ans, nextNodeCost + remaining);
        }

        return dp[src][k] = ans;
    }

    int solveRec(int n, unordered_map<int, list<pair<int, int>>> &adj, int src, int dest, int k) {
        //base case
        if(src == dest)
            return 0;

        if(k < 0)
            return INT_MAX;

        int ans = INT_MAX;

        //try every flight starting from src
        for(auto nbr : adj[src]) {
            int nextNode = nbr.first;
            int nextNodeCost = nbr.second;

            int remaining = solveRec(n, adj, nextNode, dest, k-1);

            if(remaining != INT_MAX)
                ans = min(ans, nextNodeCost + remaining);
        }

        return ans;
    }
};
```

---

## Example

Consider `n=3`, `flights=[[0,1,100],[1,2,100],[0,2,500]]`, `src=0`, `dst=2`, `k=1`:

```text
adj: 0 -> [(1,100), (2,500)],  1 -> [(2,100)]

s=-1 (index 0): node0 != dst → dp[0][0]=INT_MAX
                node1 != dst → dp[1][0]=INT_MAX
                node2 == dst → dp[2][0]=0

s=0 (index 1): node0: via 1 → dp[1][0]=INT_MAX (skip)
                       via 2 → dp[2][0]=0 → 500+0=500 → dp[0][1]=500
               node1: via 2 → dp[2][0]=0 → 100+0=100 → dp[1][1]=100
               node2 == dst → dp[2][1]=0

s=1 (index 2): node0: via 1 → dp[1][1]=100 → 100+100=200
                       via 2 → dp[2][1]=0 → 500+0=500
                       best = 200 → dp[0][2]=200
```

`dp[src][k+1] = dp[0][2] = 200` → cheapest price is **200** (`0 → 1 → 2`, using exactly 1 stop).

---

## Complexity

- **Time:** `O(k · E)` — for every `s` from `0` to `k`, every edge is examined once (via the `adj[node]` iteration across all nodes).
- **Space:** `O(n · k)` for the `dp` table, plus `O(E)` for the adjacency list.

---

## Pattern to Remember

```text
dp[node][s+1] = min cost from node to dst using at most s more stops   (s from -1 to k)
  node == dst              → 0                          (regardless of s)
  s == -1 (no stops left)  → INT_MAX                     (unless already at dst)
  otherwise                → min over flights node->nb: cost + dp[nb][s]   (dp[nb][s] = "s-1 stops" row)

answer = dp[src][k+1]

Whenever a recursive state can go one step past its "no more budget" base case (here: stops = -1),
tabulating it needs an index shift so that base row has a valid non-negative array index.
```

### Key Idea

> **A shortest-path problem with a hop-count budget needs the budget baked into the DP state, not just the node — and when the recursive base case lives at a "negative" state (here, `stops = -1`), tabulating it cleanly requires shifting every index by one so that base row gets a real array slot instead of triggering out-of-bounds access.**
