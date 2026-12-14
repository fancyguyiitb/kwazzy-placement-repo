# Sudoku Solver

## Problem

Given a partially filled 9x9 Sudoku grid (`0` marks an empty cell), fill in the remaining cells so that every row, every column, and every 3x3 box contains the digits 1-9 exactly once.

Example:

```text
3 0 6 5 0 8 4 0 0
5 2 0 0 0 0 0 0 0
0 8 7 0 0 0 0 3 1
0 0 3 0 1 0 0 8 0
9 0 0 8 6 3 0 0 5
0 5 0 0 9 0 6 0 0
1 3 0 0 0 0 2 5 0
0 0 0 0 0 0 0 7 4
0 0 5 2 0 6 3 0 0
→
3 1 6 5 7 8 4 9 2
5 2 9 1 3 4 7 6 8
4 8 7 6 2 9 5 3 1
2 6 3 4 1 5 9 8 7
9 7 4 8 6 3 1 2 5
8 5 1 7 9 2 6 4 3
1 3 8 9 4 7 2 5 6
6 9 2 3 5 1 8 7 4
7 4 5 2 8 6 3 1 9
```

---

## Intuition

Classic constraint-satisfaction backtracking: find the first empty cell, try placing each digit `1..9` in it, and for every digit that doesn't immediately violate a row/column/box rule, recursively try to solve the rest of the grid with that digit in place. If the recursive call succeeds, the whole puzzle is solved. If it fails (every digit leads to a dead end further down), undo the placement (reset to `0`) and let the caller try its own next candidate — this is the "backtrack" step that lets the search retry different combinations instead of getting permanently stuck on a bad early guess.

---

## Approach

**`solve(mat)`**:
1. Scan for the first empty cell (`mat[i][j] == 0`).
2. If none found, every cell is filled → `true` (solved).
3. Otherwise, try each digit `1..9`: if `isSafe(mat, i, j, num)`, place it, recurse. If the recursive call returns `true`, propagate `true` up immediately (solution found). Otherwise, reset the cell to `0` and try the next digit.
4. If no digit works for this cell, return `false` (this branch is a dead end — the caller needs to backtrack further).

**`isSafe(mat, row, col, num)`** — checks `num` isn't already present in `row`'s row, `col`'s column, or the 3x3 box containing `(row, col)` (found via `row - row % 3`, `col - col % 3`, which round down to that box's top-left corner).

**`solveSudoku(mat)`** — public entry point, just kicks off `solve(mat)` (the grid is modified in place).

---

## Bug found and fixed

**Malformed function signature — compile error.** `solveSudoku`'s parameter was written as `vector<vector<int> &mat>` — the `&` and the closing `>` were misplaced *inside* the template argument list, which doesn't parse as a valid type at all. Confirmed via g++: `"template argument 1 is invalid"`, `"invalid template-id"`, and several follow-on errors from `mat` never actually being declared.

**Fix:** corrected to `vector<vector<int>> &mat` — a reference to a 2D vector of ints, matching every other function in the file.

**Re-verified** after the fix: compiles cleanly, and solving the classic example above produces a grid that satisfies all three Sudoku constraints (checked programmatically — no duplicate in any row, column, or 3x3 box).

---

## Code

```cpp
class Solution {
    public:
        // BUG FIX: the parameter was written `vector<vector<int> &mat>` — the `&` and the
        // closing `>` were misplaced inside the template argument list, which doesn't parse as a
        // type at all (confirmed via g++: "template argument 1 is invalid", "invalid
        // template-id"). Fixed to `vector<vector<int>> &mat` — a reference to a 2D int vector.
        void solveSudoku(vector<vector<int>> &mat) {
            solve(mat);
        }

        // Standard backtracking: find the first empty cell, try every digit 1-9 in it, and for
        // each digit that's locally valid (isSafe), recurse to solve the REST of the grid. If
        // that recursive call succeeds, the whole grid is solved — propagate `true` all the way
        // up. If no digit works (or a placed digit's recursive call fails), reset the cell to 0
        // and let the caller try its next candidate digit.
        bool solve(vector<vector<int>> &mat) {
            int n = mat.size();

            //try to find an empty cell
            for(int i=0; i < n; i++) {
                for(int j=0; j < n; j++) {
                    if(mat[i][j] == 0) { // empty cell found
                        for(int num = 1; num <= 9; num++) {
                            if(isSafe(mat, i, j, num)) {
                                mat[i][j] = num; // place the number

                                if(solve(mat)) // recursively try to solve the rest
                                    return true;

                                mat[i][j] = 0; // backtrack
                            }
                        }
                        return false; // no valid number found for this cell
                    }
                }
            }
            return true; // all cells filled
        }

        // A digit is valid at (row, col) only if it doesn't already appear in that row, that
        // column, or that 3x3 box — the three Sudoku rules checked independently.
        bool isSafe(vector<vector<int>> &mat, int row, int col, int num) {
            // Check row and column, value should not be present in the same row or column
            for(int x = 0; x < 9; x++) {
                if(mat[row][x] == num || mat[x][col] == num)
                    return false;
            }

            // Check 3x3 subgrid: `row - row % 3` rounds `row` down to the top-left row of its
            // own 3x3 box (e.g. rows 3,4,5 all round down to 3), same idea for the column
            int startRow = row - row % 3, startCol = col - col % 3;
            for(int i = 0; i < 3; i++) {
                for(int j = 0; j < 3; j++) {
                    if(mat[i + startRow][j + startCol] == num)
                        return false;
                }
            }
            return true;
        }
};
```

---

## Example

A small illustrative trace (not the full 9x9 puzzle, which has too many steps to show in full):

```text
solve finds the first empty cell at (0,1) in the example grid above.
Tries num=1: isSafe? row 0 has no 1, column 1 has no 1, box (0,0)'s 3x3 has no 1 -> safe!
  place 1 at (0,1); recurse to solve the rest of the grid...
  (eventually, either this recursive call succeeds and returns true all the way back up,
   filling the whole grid — as it does for this particular puzzle — or it eventually hits a
   dead end somewhere deep in the recursion, in which case (0,1) gets reset to 0 and the next
   candidate digit, e.g. num=2, is tried instead)
```

For the full example puzzle above, placing `1` at `(0,1)` does lead to a complete, valid solution — matching the "Problem" section's expected output.

---

## Complexity

- **Time:** Worst case exponential (`O(9^(number of empty cells))`), since backtracking may need to try many digit combinations — but in practice, the `isSafe` pruning eliminates most branches almost immediately, so real Sudoku puzzles solve very fast.
- **Space:** `O(1)` extra space beyond the input grid (ignoring recursion stack), plus `O(number of empty cells)` recursion depth in the worst case.

---

## Pattern to Remember

```text
solve(grid):
  find first empty cell (i,j); if none: return true (solved)
  for num in 1..9:
    if isSafe(grid, i, j, num):
      grid[i][j] = num
      if solve(grid): return true
      grid[i][j] = 0   (backtrack)
  return false   (no digit worked here — this whole branch is a dead end)
```

### Key Idea

> **Constraint-satisfaction backtracking is "try, recurse, and undo if it doesn't pan out" — the `mat[i][j] = 0` reset after a failed recursive call is what lets the search retry the SAME cell with a different digit, rather than getting permanently committed to an early guess that turns out to be wrong only several cells later.**
