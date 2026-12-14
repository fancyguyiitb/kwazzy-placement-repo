# Largest Square Formed in a Matrix

## Problem

Given a binary matrix `mat`, find the side length of the **largest square submatrix containing only 1s**.

Examples:

```text
mat = [[0,1,1,0],
       [1,1,1,1],
       [0,1,1,1],
       [1,1,1,1]] → 3   (a 3x3 block of 1s exists in the bottom-right area)

mat = [[0,0],
       [0,0]] → 0   (no 1s at all)
```

---

## Intuition

Define `dp[i][j]` = the side length of the **largest all-1s square whose top-left corner is at `(i, j)`**. If `mat[i][j] == 0`, no square can start there, so `dp[i][j] = 0`. If `mat[i][j] == 1`, the square can only grow as large as the smallest of the three squares that would extend it by one more row/column: the one starting immediately to the **right** `(i, j+1)`, immediately **below** `(i+1, j)`, and diagonally **down-right** `(i+1, j+1)` — a square can only be as big as its most-constrained side. That gives `dp[i][j] = 1 + min(right, down, diagonal)`.

---

## Approach

**Recursive brute force — `solveRec(mat, i, j, ans)`:**

1. Base case: `i >= mat.size() || j >= mat[0].size()` → `0` (out of bounds, no square starts here).
2. Compute `right = solveRec(mat, i, j+1, ans)`, `diagonal = solveRec(mat, i+1, j+1, ans)`, `down = solveRec(mat, i+1, j, ans)`.
3. If `mat[i][j] == 1`: `side = 1 + min(right, diagonal, down)`, update the global-best `ans = max(ans, side)`, and return `side`.
4. Otherwise return `0`.

**Memoization — `solveMem(mat, i, j, ans, dp)`:** same recursion, caching `dp[i][j]`.

**Tabulation — `solveTab(mat, ans)`:**

1. `dp[i][j]` as defined above, with an extra padding row/column (`dp` sized `(n+1) x (m+1)`, all zero) acting as the "out of bounds → 0" base case.
2. Fill bottom-up: `i` from `n-1` down to `0`, `j` from `m-1` down to `0` — this order guarantees `dp[i][j+1]` (right), `dp[i+1][j]` (down), and `dp[i+1][j+1]` (diagonal) are all already computed when `dp[i][j]` is filled.
3. If `mat[i][j] == 1`: `dp[i][j] = 1 + min(right, diagonal, down)`, updating `ans`. Cells with `mat[i][j] == 0` are left at their initialized `0`.
4. `ans` (tracked via the `&ans` reference parameter throughout) holds the final answer.

**Space-optimized tabulation — `solveSpaceOpt(mat, ans)`:**

Since row `i` only ever reads row `i+1` (and itself, for the `right` neighbor, already computed earlier in the same pass since `j` decreases), two 1D arrays (`next` = row `i+1`, `curr` = row `i` being filled) replace the full 2D table, each padded with a trailing `0` at index `m` for the boundary case, with `next = curr` after each `i` pass.

`maxSquare` guards against an all-zero matrix: `ans` starts at `INT_MIN` and is only ever raised when a `1` cell is found, so the final return converts a still-`INT_MIN` `ans` (no `1`s anywhere) to the correct answer of `0`.

---

## Code

```cpp
class Solution {
  public:
    int maxSquare(vector<vector<int>>& mat) {
        // ans is only ever updated when a mat[i][j] == 1 cell is found (see solveSpaceOpt below), so
        // it must start at 0 (not INT_MIN) to correctly report "no square" for an all-zero matrix.
        int ans = INT_MIN;
        solveSpaceOpt(mat, ans);

        return ans == INT_MIN ? 0 : ans;
    }

    // dp[i][j] (rolling here as curr[j]/next[j]) = side length of the largest all-1s square whose
    // TOP-LEFT corner is at (i, j). It can only be as big as the smallest of the 3 squares that
    // could extend it by one row/column: the one starting one cell to the right, one cell down, and
    // one cell diagonally down-right — if any of those is smaller, this square is capped by it too.
    int solveSpaceOpt(vector<vector<int>>& mat, int &ans) {
        int n = mat.size();
        int m = mat[0].size();

        // next = row i+1 (already fully computed), curr = row i being filled; both padded with an
        // extra trailing 0 at index m to act as the "out of bounds" base case
        vector<int> next(m + 1, 0);
        vector<int> curr(m + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {

                // curr[j+1] was already computed this same pass (j decreases), so it's valid to read
                int right = curr[j + 1];
                int diagonal = next[j + 1];
                int down = next[j];

                if (mat[i][j] == 1) {
                    int side = 1 + min({right, diagonal, down});

                    ans = max(ans, side);
                    curr[j] = side;
                } 
                else {
                    // a 0 cell can't be part of any square, so no square can have its top-left here
                    curr[j] = 0;
                }
            }

            next = curr;
        }

        return next[0];
    }

    int solveTab(vector<vector<int>>& mat, int &ans) {
        int n = mat.size();
        int m = mat[0].size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for(int i = n-1; i >= 0; i--) {
            for(int j = m - 1; j >= 0; j--) {
                int right = dp[i][j + 1];
                int diagonal = dp[i + 1][j + 1];
                int down = dp[i + 1][j];

                if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
                    int side = 1 + min({right, diagonal, down});
                    ans = max(ans, side);
                    dp[i][j] = side;
                }
            }
        }

        return dp[0][0];
    }

    int solveMem(vector<vector<int>> &mat, int i, int j, int &ans, vector<vector<int>> &dp) {
        if(i >= mat.size() || j >= mat[0].size())
            return 0;

        if(dp[i][j] != -1)
            return dp[i][j];

        int right = solveMem(mat, i, j + 1, ans, dp);
        int diagonal = solveMem(mat, i + 1, j + 1, ans, dp);
        int down = solveMem(mat, i + 1, j, ans, dp);

        if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
            int side = 1 + min(right, min(diagonal, down)); //side will be 1 + minimum of right, diagonal and down because we can only form a square if all three are 1
            ans = max(ans, side);
            return dp[i][j] = side;
        } 
        return dp[i][j] = 0; //if the current cell is 0, then we cannot form a square
    }

    int solveRec(vector<vector<int>> &mat, int i, int j, int &ans) {
        if(i >= mat.size() || j >= mat[0].size())
            return 0;

        int right = solveRec(mat, i, j + 1, ans);
        int diagonal = solveRec(mat, i + 1, j + 1, ans);
        int down = solveRec(mat, i + 1, j, ans);

        if(mat[i][j] == 1) { //check if the current cell is 1, then only we can form a square
            int side = 1 + min(right, min(diagonal, down)); //side will be 1 + minimum of right, diagonal and down because we can only form a square if all three are 1
            ans = max(ans, side);
            return side;
        } 
        return 0; //if the current cell is 0, then we cannot form a square
    }
};
```

---

## Example

Consider `mat = [[1,1],[1,1]]` (`n = m = 2`), using `solveTab`:

```text
Padded base row/col dp[2][*] = dp[*][2] = 0

i=1 (bottom row):
  j=1: mat[1][1]=1 → right=dp[1][2]=0, diagonal=dp[2][2]=0, down=dp[2][1]=0 → side=1+0=1 → dp[1][1]=1
  j=0: mat[1][0]=1 → right=dp[1][1]=1, diagonal=dp[2][1]=0, down=dp[2][0]=0 → side=1+min(1,0,0)=1 → dp[1][0]=1

i=0 (top row):
  j=1: mat[0][1]=1 → right=dp[0][2]=0, diagonal=dp[1][2]=0, down=dp[1][1]=1 → side=1+min(0,0,1)=1 → dp[0][1]=1
  j=0: mat[0][0]=1 → right=dp[0][1]=1, diagonal=dp[1][1]=1, down=dp[1][0]=1 → side=1+min(1,1,1)=2 → dp[0][0]=2
```

`ans = 2` (updated when `dp[0][0] = 2` was computed) — the whole `2x2` matrix is a square of all 1s, side length **2**.

---

## Complexity

- **Time:** `O(n·m)` — every cell computed once, `O(1)` work per cell.
- **Space:** `O(n·m)` for `solveTab`'s padded table; `O(m)` for `solveSpaceOpt`'s two rolling 1D arrays.

---

## Pattern to Remember

```text
dp[i][j] = side length of largest all-1s square with top-left corner at (i, j)
  mat[i][j] == 0 → 0
  mat[i][j] == 1 → 1 + min(dp[i][j+1], dp[i+1][j], dp[i+1][j+1])   (right, down, diagonal)

answer = max over all dp[i][j]   (tracked via a running `ans`, not just dp[0][0])
```

### Key Idea

> **A square is only as strong as its weakest extension — capping growth by the minimum of the right, down, and diagonal neighbors is what forces every cell inside the square to actually be `1`, since any smaller neighbor means that direction can't support the full square size.**
