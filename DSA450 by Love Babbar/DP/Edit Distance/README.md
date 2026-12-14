# Edit Distance

Given two strings `s1` and `s2`, finds the minimum number of insert/delete/replace operations needed to transform `s1` into `s2`.

## Class: `Solution`

| Member | Description |
|---|---|
| `int editDistance(string& s1, string& s2)` | Entry point. Handles the trivial cases where either string is empty directly, then delegates to `solveSpaceOptimised`. |
| `int solveSpaceOptimised(string &s1, string &s2)` | Same recurrence as `solveTab`, but collapsed to two 1D arrays (`curr`, `next`) instead of a full 2D table. This is the version `editDistance()` actually calls. |
| `int solveTab(string &s1, string &s2)` | Bottom-up tabulation with a full 2D `dp[i][j]` table. |
| `int solveMem(int i, int j, string &s1, string &s2, vector<vector<int>> &dp)` | Top-down memoization of the same recurrence. |
| `int solveRec(int i, int j, string &s1, string &s2)` | Plain recursion, no memoization. |

## Approach

State: `solve(i, j)` = minimum operations to transform `s1[i..]` (the suffix of `s1` starting at `i`) into `s2[j..]`.

Base cases:
- `i == s1.length()` (s1 exhausted): every remaining character of `s2[j..]` must be **inserted** → cost `s2.length() - j`.
- `j == s2.length()` (s2 exhausted): every remaining character of `s1[i..]` must be **deleted** → cost `s1.length() - i`.

Transition:
- If `s1[i] == s2[j]`, no operation is needed on these characters — just move both pointers forward: `solve(i, j) = solve(i+1, j+1)`.
- Otherwise, try all three operations and take the cheapest:
  ```
  insert  = 1 + solve(i,   j+1)   // insert s2[j] into s1 at this position, then match the rest of s2
  delete  = 1 + solve(i+1, j)     // delete s1[i], then continue matching s1's remainder against s2
  replace = 1 + solve(i+1, j+1)   // overwrite s1[i] with s2[j], then move both pointers
  solve(i, j) = 1 + min(insert-1, delete-1, replace-1)  // i.e. 1 + min of the three sub-results
  ```

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion on `(i, j)`. Exponential time.
2. **`solveMem`** — Top-down memoization with `dp[i][j]`, `-1` sentinel for "not yet computed". O(n·m) time.
3. **`solveTab`** — Bottom-up tabulation with a full `(n+1) × (m+1)` table, filling `dp[i][j]` for `i` from `n-1` down to `0` and `j` from `m-1` down to `0`, after seeding the two base-case edges (`dp[n][j] = m-j` for `j = 0..m-1`, and `dp[i][m] = n-i` for `i = 0..n-1`; `dp[n][m]` is left at its default `0`, correctly representing "both strings exhausted, nothing left to do").
4. **`solveSpaceOptimised`** — Same recurrence, but since `dp[i][*]` only ever depends on row `i+1` (`next`) and earlier-computed entries in row `i` itself (`curr`), the full 2D table collapses to two 1D arrays. This is the version `editDistance()` calls.

## The "catch" in `solveSpaceOptimised`

The comment in the code (`//actual CATCH: how to handle base cases`) flags the trickiest part of collapsing this particular DP to 1D: the base case `dp[i][m] = n-i` (s2 exhausted) depends on **which row `i` is currently being computed**, so it can't be seeded once before the loop the way `dp[n][j] = m-j` (s2's base row) can. Instead, `curr[m] = n - i;` is re-set at the top of the inner loop on every iteration, once per row `i`, ensuring `curr[m]` always reflects the current row's "s2 exhausted" cost before any `curr[j]` in that row is computed (since `curr[j+1]` can reference `curr[m]` when `j == m-1`). It's set redundantly every inner-loop iteration rather than once per outer iteration — harmless (just a constant amount of repeated work), but it's the detail that makes the space-optimized version behave identically to the full 2D table despite discarding all but the two most recent rows.

## Dry run

`s1 = "horse"`, `s2 = "ros"` (a classic example; expected answer `3`)

Tracing `solveSpaceOptimised`, `n=5`, `m=3`. Seed `next` (representing row `i=5`, "s1 exhausted"): `next = [3, 2, 1, 0]` (i.e. `next[j] = 3-j` for `j=0,1,2`; `next[3]` stays `0` by default, matching `dp[5][3]=0`).

| `i` (`s1[i]`) | `curr[3]` (`= 5-i`) | `curr[2]` | `curr[1]` | `curr[0]` |
|---|---|---|---|---|
| 4 (`e`) | 1 | `min(1+curr[3], 1+next[2], 1+next[3]) = min(2,2,1) = 1` | `min(1+curr[2], 1+next[1], 1+next[2]) = min(2,3,2) = 2` | `min(1+curr[1], 1+next[0], 1+next[1]) = min(3,4,3) = 3` |
| 3 (`s`) | 2 | `s1[3]='s'==s2[2]='s'` → `next[3] = 1` | `min(1+curr[2],1+next[1],1+next[2]) = min(2,3,2) = 2` | `min(1+curr[1],1+next[0],1+next[1]) = min(3,4,3) = 3` |
| 2 (`r`) | 3 | `min(1+curr[3],1+next[2],1+next[3]) = min(4,2,3) = 2` | `min(1+curr[2],1+next[1],1+next[2]) = min(3,3,2) = 2` | `s1[2]='r'==s2[0]='r'` → `next[1] = 2` |
| 1 (`o`) | 4 | `min(1+curr[3],1+next[2],1+next[3]) = min(5,3,4) = 3` | `s1[1]='o'==s2[1]='o'` → `next[2] = 2` | `min(1+curr[1],1+next[0],1+next[1]) = min(3,3,3) = 3` |
| 0 (`h`) | 5 | `min(1+curr[3],1+next[2],1+next[3]) = min(6,4,5) = 4` | `min(1+curr[2],1+next[1],1+next[2]) = min(5,3,4) = 3` | `min(1+curr[1],1+next[0],1+next[1]) = min(4,4,3) = 3` |

After row `i=0`, `next = curr = [3, 3, 4, 5]`. `solveSpaceOptimised` returns `next[0] = 3`.

This matches the well-known transformation `horse → rorse` (replace `h`→`r`) `→ rose` (delete `r`) `→ ros` (delete `e`) — 3 operations.

## Complexity
- Time: O(n·m) for `solveMem`/`solveTab`/`solveSpaceOptimised`, O(3ⁿ) worst case for `solveRec`
- Space: O(n·m) for `solveMem`/`solveTab`'s 2D table, O(m) for `solveSpaceOptimised`, plus O(n+m) recursion stack depth for the recursive variants
