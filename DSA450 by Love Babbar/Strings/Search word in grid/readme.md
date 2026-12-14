# Search a Word in a Grid

## Problem

Given a 2D character matrix `mat` and a string `word`, find every starting cell `(i, j)` from which `word` can be read out in a **straight line**, in any of the **8 directions** (horizontal, vertical, or diagonal).

Examples:

```text
mat = [['Z','A','B','C']]
word = "ABC"
→ [[0, 1]]   (reading rightward from column 1: A, B, C)
```

---

## Intuition

Unlike a "snake path" word search (which can turn at every step and needs backtracking), this variant only searches **straight lines** — the direction is fixed once chosen, so no cell can ever be revisited within a single check, and no `visited` tracking is needed. For every cell, try it as a potential starting point, and for each of the 8 fixed directions, walk in a straight line and check whether every character matches.

---

## Approach

**`searchWord(mat, word)`:**

1. `dx`/`dy` encode the 8 possible directions (all combinations of `-1, 0, 1` except `(0,0)`).
2. For every cell `(i, j)` in the grid:
   - If `mat[i][j] != word[0]`, this cell can't be a starting point — `continue` to the next cell (**not** `break`, which would incorrectly abandon the rest of the row).
   - Otherwise, try all 8 directions: call `solve(i, j, dx[dir], dy[dir], mat, word, n, m)`. If any direction matches, record `(i, j)` as a starting cell and stop trying further directions for this cell (one match per starting cell is enough).
3. Return `result`.

**`solve(x, y, dx, dy, mat, word, n, m)`:** checks whether `word` reads out correctly in a straight line starting at `(x, y)`, stepping `(dx, dy)` per character. For each character index `k`, compute `(x + k*dx, y + k*dy)`; if it's out of bounds or doesn't match `word[k]`, the line fails. If every character matches, return `true`.

---

## Bugs found and fixed

This file had several issues preventing it from compiling or working correctly, confirmed by compiling and running test cases:

1. **Typo**: `usig namespace std;` → `using namespace std;` (wouldn't compile).
2. **Wrong loop bound**: the column loop used `j < n` (row count) instead of `j < m` (column count). For a non-square matrix with more columns than rows, this silently skipped checking most columns as starting points entirely. Verified: for a `1x6` grid with `"XYZ"` starting at column `3`, the buggy bound (`j < n = 1`) would never even reach column `3`; the fixed version correctly finds it at `(0, 3)`.
3. **`break` instead of `continue`**: when a cell's first character didn't match `word[0]`, the code used `break`, which exits the entire column loop for that row — abandoning every remaining column in the row, even ones that might start a valid match. Verified: for the row `"ZABC"` with `word = "ABC"`, the buggy version would `break` immediately at column `0` (`'Z' != 'A'`) and never check column `1`; the fixed version correctly finds the match at `(0, 1)`.
4. **Undefined variable**: `solve(i, j, dx[d], dy[d], ...)` referenced `d`, which doesn't exist — the loop variable is named `dir`. This wouldn't compile.
5. **Missing `return`**: `searchWord` built up `result` but never returned it, falling off the end of a non-`void` function.

---

## Code

```cpp
class Solution {
  public:
    vector<vector<int>> searchWord(vector<vector<char>> &mat, string &word) {
        vector<vector<int>> result;
        int n = mat.size(), m = mat[0].size();
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        //start from every cell and check in all 8 directions
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                // this cell can't be the start of a match — skip just this cell (not the rest of
                // the row!) and keep checking the other columns
                if(mat[i][j] != word[0])
                    continue;

                //search a direction completely for the word, before moving to the next direction
                for(int dir = 0; dir < 8; dir++) {
                    if(solve(i, j, dx[dir], dy[dir], mat, word, n, m)) {
                        result.push_back({i, j});
                        break;
                    }
                }

            }
        }

        return result;
    }

    // checks whether `word` matches in a STRAIGHT LINE starting at (x,y), stepping by (dx,dy) each
    // character — no backtracking/visited tracking needed here, since a straight line in a fixed
    // direction never revisits a cell
    bool solve(int x, int y, int dx, int dy, vector<vector<char>> &mat, string &word, int n, int m) {
        //keep searching for the word in the given direction
        for(int k = 0; k < word.size(); k++) {
            int newX = x + k * dx;
            int newY = y + k * dy;

            //check if the new coordinates are valid
            if(newX < 0 || newX >= n || newY < 0 || newY >= m)
                return false;

            //check if the character at the new coordinates matches the character in the word
            if(mat[newX][newY] != word[k])
                return false;
        }

        return true; //everything matched, return true
    }
};
```

---

## Example

Consider `mat = [['Z','A','B','C']]`, `word = "ABC"`:

```text
i=0,j=0: mat[0][0]='Z' != word[0]='A' -> skip (continue to j=1)
i=0,j=1: mat[0][1]='A' == word[0] -> try all 8 directions
  dir=(0,1) (rightward): k=0:(0,1)='A' ok; k=1:(0,2)='B' ok; k=2:(0,3)='C' ok -> match!
  result = [[0,1]]
i=0,j=2: mat[0][2]='B' != 'A' -> skip
i=0,j=3: mat[0][3]='C' != 'A' -> skip
```

`searchWord` returns **`[[0, 1]]`**.

---

## Complexity

- **Time:** `O(n * m * 8 * L)` where `L = word.length()` — every cell tries up to 8 directions, each doing an `O(L)` straight-line check.
- **Space:** `O(1)` extra beyond the output list (no visited tracking needed for straight-line search).

---

## Pattern to Remember

```text
for every cell (i,j):
  if mat[i][j] != word[0]: continue   (skip just this cell, never break the row!)
  for each of 8 fixed directions:
    if straight-line match from (i,j) in that direction: record (i,j); stop trying more directions
```

### Key Idea

> **A fixed-direction straight-line search never needs backtracking or a visited set — every position in the line is uniquely determined by the starting cell and step count (`x + k*dx, y + k*dy`), so there's no possibility of accidentally revisiting a cell within one direction's check.**
