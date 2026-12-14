# Binomial Coefficient — nCr

Computes `C(n, r)` — the number of ways to choose `r` items from `n` — via Pascal's triangle's additive recurrence rather than the factorial formula `n! / (r! · (n-r)!)` referenced in the file's own comment.

## Class: `Solution`

| Member | Description |
|---|---|
| `int nCr(int n, int r)` | Entry point; delegates to `solveTab(n, r)`. |
| `int solveTab(int n, int r)` | Bottom-up tabulation of Pascal's triangle, filling `dp[i][j] = C(i, j)` for `i` from `0` to `n` and `j` from `0` to `r`. |
| `int solveMem(int n, int r, vector<vector<int>> &dp)` | Top-down memoized version of the same recurrence, `-1` sentinel for "not yet computed". |
| `int solveRec(int n, int r)` | Plain recursion on the same recurrence, no memoization. |

## Approach — why addition, not multiplication

The textbook formula `C(n,r) = n! / (r! · (n-r)!)` has two practical problems: factorials grow enormous very fast (overflowing even 64-bit integers for modest `n`), and the file's own comment flags a subtler trap in the alternative multiplicative recurrence `C(n,r) = (n/r) · C(n-1, r-1)` — in C++, `n/r` performs **integer division first**, truncating before the multiplication happens, which silently produces the wrong answer whenever `r` doesn't evenly divide `n`.

Pascal's identity avoids both problems entirely:
```
C(n, r) = C(n-1, r-1) + C(n-1, r)      (choosing item n: either take it, or don't)
C(n, 0) = C(n, n) = 1                   (base cases: exactly one way to choose nothing, or everything)
C(n, r) = 0                             if r > n (can't choose more items than exist)
```
Every step is a simple integer addition — no division, no factorials, no overflow-prone intermediate values, and no risk of truncation-order bugs.

## Implementations (in order of optimization)
1. **`solveRec`** — Plain recursion directly on the recurrence above. Exponential time (the classic Pascal's-triangle recursion tree, with heavy overlap between subproblems).
2. **`solveMem`** — Top-down memoization with `dp[n][r]`, `-1` sentinel for "not yet computed". O(n·r) time.
3. **`solveTab`** — Bottom-up tabulation, filling the same table row by row from `i = 0` to `n`. This is the version `nCr()` (the entry point) actually calls. The base cases (`dp[i][0] = 1` for every row, and `dp[i][i] = 1` whenever `i <= r`, i.e. whenever that diagonal entry actually fits within the table's `r+1` columns) are seeded in a separate pass before the main fill loop.

## Dry run

`nCr(5, 2)` — expected `C(5,2) = 10`

`dp` is sized `6 × 3` (rows `0..5`, columns `0..2`). Base-case seeding first: `dp[i][0] = 1` for every row; `dp[i][i] = 1` only for `i <= 2` (i.e. rows `0`, `1`, `2` — rows `3`, `4`, `5` would need a column index beyond `2`, which the table doesn't have, so they're skipped by the `if(i <= r)` guard).

Main fill loop (`i` from `1` to `5`, `j` from `1` to `2`), using `dp[i][j] = dp[i-1][j-1] + dp[i-1][j]` whenever `j < i` (the `j == i` cells were already seeded, and `j > i` cells are forced to `0`):

| i \\ j | 0 | 1 | 2 |
|---|---|---|---|
| 0 | 1 | 0 | 0 |
| 1 | 1 | 1 | 0 *(`j > i`)* |
| 2 | 1 | `dp[1][0]+dp[1][1]=1+1=2` | 1 |
| 3 | 1 | `dp[2][0]+dp[2][1]=1+2=3` | `dp[2][1]+dp[2][2]=2+1=3` |
| 4 | 1 | `dp[3][0]+dp[3][1]=1+3=4` | `dp[3][1]+dp[3][2]=3+3=6` |
| 5 | 1 | `dp[4][0]+dp[4][1]=1+4=5` | `dp[4][1]+dp[4][2]=4+6=**10**` |

`solveTab` returns `dp[5][2] = 10` — matching `C(5,2) = 10`, and visibly reproducing Pascal's triangle (column `1` reads `0,1,2,3,4,5` — each row's "choose 1" count — and column `2` reads the familiar `0,0,1,3,6,10` triangular numbers).

## Complexity
- Time: O(n·r) for `solveMem`/`solveTab`, O(2ⁿ) worst case for `solveRec`
- Space: O(n·r) for `solveMem`/`solveTab`'s `dp` table, plus O(n) recursion stack depth for the recursive variants

## Note
In `solveTab`'s main loop, the branch `else if(j == 0 || j == i) dp[i][j] = 1;` is partially dead code: the loop's own bounds (`j` starts at `1`) mean `j == 0` can never actually occur there — only the `j == i` half of that condition ever fires, and even then it's redundant with (re-assigns the same value already set by) the base-case seeding loop above it. Harmless, but not doing anything the seeding loop hadn't already done.
