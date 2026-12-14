# Travelling Salesman Problem (TSP)

## Problem

Given a `cost` matrix where `cost[i][j]` is the cost of travelling from city `i` to city `j`, and `n` total cities, find the **minimum cost** of a tour that starts at city `0`, visits **every city exactly once**, and returns to city `0`.

Examples:

```text
cost = [[0, 10, 15, 20],
        [10, 0, 35, 25],
        [15, 35, 0, 30],
        [20, 25, 30, 0]]   → 80   (0 → 1 → 3 → 2 → 0)
```

---

## Intuition

A brute-force tour enumeration is `O(n!)`. The key insight for the DP speed-up: what matters for future decisions isn't *which order* cities were visited in, only *which set* of cities has been visited so far, plus the *current city*. That set fits in a **bitmask** (`n ≤ ~20` cities), so the state becomes `(curr, mask)` — current city and the set of visited cities — collapsing the `O(n!)` search space down to `O(n · 2^n)` states.

---

## Approach

**Recursive brute force — `solveRec(curr, mask, cost, n)`:**

1. Base case: `mask == (1 << n) - 1` (all cities visited) → return `cost[curr][0]` (cost to return to the start).
2. Otherwise, try visiting every unvisited `city` (`(mask & (1 << city)) == 0`): `cost[curr][city] + solveRec(city, mask | (1 << city), cost, n)`, and take the `min` over all choices.

Here `mask` starts at `1` (only city `0` visited) with `curr = 0`.

**Memoization — `solveMem(curr, mask, cost, n, dp)`:** same recursion, caching `dp[curr][mask]`.

**Tabulation — `solveTab(cost)`:**

Since the recursive version's base case depends on the *end* of the mask, tabulating it bottom-up directly is awkward, so this version builds the mask **forward** instead:

1. `dp[city][mask]` = minimum cost to reach `city`, having visited exactly the set `mask` (starting and ending accounting handled separately).
2. Start at city `0` with only city `0` visited: `dp[0][1] = 0`, everything else `INT_MAX`.
3. For every `mask` from `1` to `2^n - 1`, for every `curr` city that's part of `mask` and reachable (`dp[curr][mask] != INT_MAX`), try extending to every unvisited `city`:
   - `newMask = mask | (1 << city)`
   - `dp[city][newMask] = min(dp[city][newMask], dp[curr][mask] + cost[curr][city])`
4. After filling, for the full mask (`totalMasks - 1`, all cities visited), the answer is the minimum over every ending city `i` (`i != 0`) of `dp[i][fullMask] + cost[i][0]` (cost to close the loop back to city `0`).

---

## Code

```cpp
class Solution {
  public:
    int tsp(vector<vector<int>>& cost) {
        int n = cost.size();
        // cost[i][j] = cost to go from city i to city j, total cities = n
        vector<vector<int>> dp(n, vector<int>(1 << n, -1));

        // we have to visit each city exactly once, and return back to starting city
        return solveTab(cost);
    }

    int solveTab(vector<vector<int>>& cost) {

        int n = cost.size();

        if (n == 1)
            return 0;

        int totalMasks = 1 << n;

        vector<vector<int>> dp(
            n, vector<int>(totalMasks, INT_MAX)
        );

        // Start at city 0, with only city 0 visited
        dp[0][1] = 0;

        for (int mask = 1; mask < totalMasks; mask++) {

            for (int curr = 0; curr < n; curr++) {

                // Current city must be part of the visited set
                if ((mask & (1 << curr)) == 0)
                    continue;

                // Avoid INT_MAX overflow
                if (dp[curr][mask] == INT_MAX)
                    continue;

                for (int city = 0; city < n; city++) {

                    // Skip already visited cities
                    if ((mask & (1 << city)) != 0)
                        continue;

                    int newMask = mask | (1 << city);

                    dp[city][newMask] = min(
                        dp[city][newMask],
                        dp[curr][mask] + cost[curr][city]
                    );
                }
            }
        }

        int fullMask = totalMasks - 1;
        int minCost = INT_MAX;

        // Finish at any city except 0, then return to 0
        for (int i = 1; i < n; i++) {

            if (dp[i][fullMask] == INT_MAX)
                continue;

            minCost = min(
                minCost,
                dp[i][fullMask] + cost[i][0]
            );
        }

        return minCost;
    }

    int solveMem(int curr, int mask, vector<vector<int>>& cost, int n, vector<vector<int>>& dp) {
      // base case when all cities are visited, we return to starting city
      if(mask == (1 << n) - 1) { // if all n bits are set to 1, means all cities are visited
        return cost[curr][0];
      }
      if(dp[curr][mask] != -1) {
        return dp[curr][mask];
      }
      int minCost = INT_MAX;

      // for each city, we check if it is visited or not, if not we visit it and calculate the cost
      // 1 << 0 = 0001  // city 0
      // 1 << 1 = 0010  // city 1
      // 1 << 2 = 0100  // city 2
      // 1 << 3 = 1000  // city 3
      for(int city = 0; city < n; city++) {
        if((mask & (1 << city)) == 0) { // checks if city is visited or not
          // if city is not visited, we visit it and calculate the cost
          int newCost = cost[curr][city] + solveMem(city, mask | (1 << city), cost, n, dp);
          minCost = min(minCost, newCost);
        }
      }
      return dp[curr][mask] = minCost;
    }

    int solveRec(int curr, int mask, vector<vector<int>>& cost, int n) {
      // base case when all cities are visited, we return to starting city
      if(mask == (1 << n) - 1) { // if all n bits are set to 1, means all cities are visited
        return cost[curr][0];
      }
      int minCost = INT_MAX;

      // for each city, we check if it is visited or not, if not we visit it and calculate the cost
      // 1 << 0 = 0001  // city 0
      // 1 << 1 = 0010  // city 1
      // 1 << 2 = 0100  // city 2
      // 1 << 3 = 1000  // city 3
      for(int city = 0; city < n; city++) {
        if((mask & (1 << city)) == 0) { // checks if city is visited or not
          // if city is not visited, we visit it and calculate the cost
          int newCost = cost[curr][city] + solveRec(city, mask | (1 << city), cost, n);
          minCost = min(minCost, newCost);
        }
      }
      return minCost;
    }
};
```

---

## Example

Consider `n = 3` cities with cost matrix `cost = [[0,1,2],[1,0,3],[2,3,0]]`, using `solveTab`:

```text
totalMasks = 8, dp[0][001] = 0, rest = INT_MAX

mask=001 (only city 0 visited), curr=0:
  city=1: newMask=011 → dp[1][011] = min(INT_MAX, 0 + cost[0][1]=1) = 1
  city=2: newMask=101 → dp[2][101] = min(INT_MAX, 0 + cost[0][2]=2) = 2

mask=011 (cities 0,1 visited), curr=1, dp[1][011]=1:
  city=2: newMask=111 → dp[2][111] = min(INT_MAX, 1 + cost[1][2]=3) = 4

mask=101 (cities 0,2 visited), curr=2, dp[2][101]=2:
  city=1: newMask=111 → dp[1][111] = min(INT_MAX, 2 + cost[2][1]=3) = 5

fullMask = 111:
  i=1: dp[1][111] + cost[1][0] = 5 + 1 = 6
  i=2: dp[2][111] + cost[2][0] = 4 + 2 = 6

minCost = 6
```

Tour `0 → 1 → 2 → 0` costs `1 + 3 + 2 = 6`, matching the DP result.

---

## Complexity

- **Time:** `O(n^2 · 2^n)` — `2^n` masks, each with `O(n)` choices of `curr`, each trying `O(n)` next cities.
- **Space:** `O(n · 2^n)` for the `dp` table (recursive `dp[curr][mask]` or tabulated `dp[city][mask]`).

---

## Pattern to Remember

```text
dp[curr][mask] = min cost to complete the tour, currently at curr, having visited the set of cities in mask
  base case: mask == full set → cost[curr][0]   (close the loop back to start)
  transition: try every unvisited city → cost[curr][city] + dp[city][mask | (1<<city)]

Forward tabulation flips this: dp[city][mask] = min cost to REACH city having visited mask,
  built by extending dp[curr][mask] → dp[city][mask|(1<<city)]; final answer combines
  the full-mask row with the return-to-0 cost afterward.
```

### Key Idea

> **A bitmask compresses "which cities have been visited" into a single integer state, turning the `O(n!)` permutation search into `O(n · 2^n)` DP states — because only the current city and the visited set matter, not the order in which cities were visited.**
