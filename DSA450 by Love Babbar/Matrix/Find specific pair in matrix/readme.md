# Find a Specific Pair in Matrix

## Problem

Given an `n x n` matrix `mat`, find the maximum value of `mat[c][d] - mat[a][b]` such that `c > a` and `d > b` (i.e. `(c,d)` is strictly below-and-right of `(a,b)`).

Examples:

```text
mat = [[1, 2, -1, -4, -20],
       [-8, -3, 4, 2, 1],
       [3, 8, 6, 1, 3],
       [-4, -1, 1, 7, -6],
       [0, -4, 10, -5, 1]]
→ 18   (mat[4][2] - mat[1][0] = 10 - (-8) = 18)
```

---

## Intuition

For each candidate top-left cell `(a,b)`, the best possible bottom-right partner is whichever cell has the **maximum value** among all cells strictly below-and-right of it. Rather than searching that region fresh for every `(a,b)` pair (`O(n^2)` per pair, `O(n^4)` total), precompute a helper matrix `maxMat` where `maxMat[i][j]` = the maximum value in the entire submatrix from `(i,j)` to `(n-1,n-1)`. Then for any `(a,b)`, the best partner's value is just `maxMat[a+1][b+1]` — an `O(1)` lookup.

---

## Approach

1. **Base case**: `maxMat[n-1][n-1] = mat[n-1][n-1]` (a single cell's "submatrix max" is itself).
2. **Last column**: fill `maxMat[i][n-1]` bottom-up — the max value at or below row `i`, restricted to the last column: `max(mat[i][n-1], maxMat[i+1][n-1])`.
3. **Last row**: fill `maxMat[n-1][j]` right-to-left — the max value at or right of column `j`, restricted to the last row: `max(mat[n-1][j], maxMat[n-1][j+1])`.
4. **Rest of the matrix**: fill bottom-up, right-to-left: `maxMat[i][j] = max(maxMat[i+1][j], maxMat[i][j+1], mat[i][j])`. No need to also compare against `maxMat[i+1][j+1]` — that value is already captured transitively through either `maxMat[i+1][j]` or `maxMat[i][j+1]`, since both of those already account for everything below-and-right of `(i+1,j+1)`.
5. **Final scan**: for every candidate `(i,j)` (excluding the last row/column, since they have no valid `(c,d)` strictly below-and-right), compute `maxMat[i+1][j+1] - mat[i][j]` and track the maximum.

---

## Code

```cpp
class Solution {
  public:
    // Maximize mat[c][d] - mat[a][b] subject to c > a and d > b — i.e. find the best "bottom-right
    // partner cell" for each top-left cell. maxMat[i][j] is precomputed to hold the maximum value
    // anywhere in the submatrix from (i,j) to (n-1,n-1), so that for any candidate (a,b), the best
    // possible (c,d) with c>a, d>b is looked up in O(1) as maxMat[a+1][b+1].
    int findMaxValue(vector<vector<int>>& mat) {
        int n = mat.size();
        //construct the max matrix
        vector<vector<int>> maxMat(n, vector<int>(n));
        //initialise the bottom right cell!
        maxMat[n-1][n-1] = mat[n-1][n-1];
        
        //construct last column: maxMat[i][n-1] = max value at or below row i, in the last column
        for(int i = n - 2; i >= 0; i--) 
            maxMat[i][n - 1] = max(
                                mat[i][n-1],
                                maxMat[i + 1][n-1]
                                );
                                
        //construct last row: maxMat[n-1][j] = max value at or right of column j, in the last row
        for(int j = n - 2; j >= 0; j--) 
            maxMat[n-1][j] = max(
                                mat[n-1][j],
                                maxMat[n - 1][j + 1]
                                );
                                
        //populate the rest of max matrix: maxMat[i][j] = max value in the submatrix from (i,j) to
        //(n-1,n-1); no need to also compare against maxMat[i+1][j+1] since that value is already
        //captured transitively through either maxMat[i+1][j] or maxMat[i][j+1]
        for(int i = n-2; i >= 0; i--) {
            for(int j = n-2; j >= 0; j--)
                maxMat[i][j] = max({
                                maxMat[i + 1][j],
                                maxMat[i][j + 1],
                                mat[i][j]
                                });
        }
        
        int ans = INT_MIN;
        
        // for every candidate top-left cell (i,j), the best strictly-below-and-right cell's value
        // is maxMat[i+1][j+1] (the max over the whole submatrix starting one row/col further in)
        for(int i = n-2; i >= 0; i--) {
            for(int j = n-2; j >= 0; j--)
                ans = max(
                        ans,
                        maxMat[i+1][j+1] - mat[i][j]
                        );
        }
        
        return ans;
    }
};
```

---

## Example

Consider `mat = [[1,2],[3,4]]` (`n=2`):

```text
maxMat[1][1] = mat[1][1] = 4
last column (i=0): maxMat[0][1] = max(mat[0][1]=2, maxMat[1][1]=4) = 4
last row (j=0):    maxMat[1][0] = max(mat[1][0]=3, maxMat[1][1]=4) = 4
rest (i=0,j=0):    maxMat[0][0] = max(maxMat[1][0]=4, maxMat[0][1]=4, mat[0][0]=1) = 4

ans: i=0,j=0 -> maxMat[1][1] - mat[0][0] = 4 - 1 = 3
```

`findMaxValue` returns **3** — the only valid pair is `(a,b)=(0,0)`, `(c,d)=(1,1)`, giving `4 - 1 = 3`.

---

## Complexity

- **Time:** `O(n^2)` — building `maxMat` and the final scan are each a single pass over the `n x n` grid.
- **Space:** `O(n^2)` for the `maxMat` helper matrix.

---

## Pattern to Remember

```text
maxMat[i][j] = max value in the submatrix from (i,j) to (n-1,n-1)
  base: maxMat[n-1][n-1] = mat[n-1][n-1]
  last row/col: 1D suffix max
  elsewhere: max(maxMat[i+1][j], maxMat[i][j+1], mat[i][j])

answer = max over (i,j) of maxMat[i+1][j+1] - mat[i][j]
```

### Key Idea

> **"Best pair under a positional constraint" (here: strictly below-and-right) often reduces to precomputing a suffix-max structure — once every cell knows the best value in "everything after it" under the relevant ordering, each candidate's optimal partner becomes an O(1) lookup instead of a fresh search.**
