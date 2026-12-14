# Knight's Tour Problem

## Problem

Given an `n x n` chessboard, find a sequence of knight moves, starting from `(0,0)`, that visits every cell exactly once. Return the board with each cell labeled by the move number it was visited on (`0` for the start), or an empty result if no such tour exists.

Example:

```text
n = 5 -> (actual output of this exact algorithm, exploring moves in the dx/dy order below)
 0  5 14  9 20
13  8 19  4 15
18  1  6 21 10
 7 12 23 16  3
24 17  2 11 22
```

---

## Intuition

Classic backtracking over an exponentially large search space: from the current cell, try each of the 8 possible knight moves. For any move that lands on a still-unvisited, in-bounds cell, recurse — marking that cell with the current move count. If a full tour is ever completed (every cell visited), that success needs to propagate all the way back up through every level of recursion without being undone. If a branch runs out of valid moves before completing the tour, it's a dead end: unmark the current cell (reset to `-1`) and let the caller try a different move instead.

---

## Approach

**`solve(board, row, col, moves, n)`**:

1. Mark `board[row][col] = moves` (this must happen before the completion check, since the very last cell visited also needs to be marked).
2. If `moves == n*n - 1`, every cell has been visited → `true`.
3. Try each of the 8 knight-move offsets (`dx[k], dy[k]`): if the resulting cell is in bounds and unvisited (`board[newRow][newCol] == -1`), recurse with `moves + 1`. If that recursive call succeeds, propagate `true` immediately.
4. If no move leads to a complete tour, this cell is a dead end for this path: reset `board[row][col] = -1` (undo the mark) and return `false`.

**`knightTour(n)`** initializes an `n x n` board of `-1`s and kicks off `solve` from `(0,0)` with `0` moves made.

---

## Code

```cpp
class Solution {
  public:
    // A knight's tour visits every cell of an n x n board EXACTLY once, moving only in valid
    // knight-moves. Starting fixed at (0,0), backtracking tries all 8 possible knight moves from
    // the current cell, recursing into any unvisited one; if a full tour (n*n-1 moves) is ever
    // reached, that success propagates all the way back up through every recursive call.
    vector<vector<int>> knightTour(int n) {
        vector<vector<int>> board(n, vector<int>(n, -1));
        bool found = solve(board, 0, 0, 0, n);
        return found ? board : vector<vector<int>>(); // return empty vector if no solution found
    }

    bool solve(vector<vector<int>> &board, int row, int col, int moves, int n) {
        //we can be on the last cell, so first we mark the current cell with the move number
        board[row][col] = moves;

        if(moves == n * n - 1) //if we have filled all the cells, we have found a solution
            return true;

        // the 8 possible (dx, dy) offsets of a knight's L-shaped move, in all 8 rotations/reflections
        int dx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
        int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};

        //try all 8 possible moves of a knight
        for(int k=0; k < 8; k++) {
            int newRow = row + dx[k];
            int newCol = col + dy[k];

            //check if the new position is valid and not already visited
            if(newRow >= 0 && newRow < n && newCol >= 0 && newCol < n && board[newRow][newCol] == -1) {
                if(solve(board, newRow, newCol, moves + 1, n)) //if we found a solution from this move, return true
                    return true;
            }
        }
        //if no solution is found from this position, backtrack: undo the move-number marking so
        //a DIFFERENT path that later revisits this cell can correctly treat it as unvisited again
        board[row][col] = -1;
        return false;
    }
};
```

---

## Example

For a trivial `n = 1` board: `solve(board, 0, 0, 0, 1)` immediately marks `board[0][0] = 0`, and since `moves (0) == n*n-1 (0)`, returns `true` right away — a single-cell "tour" needs no actual moves.

For `n = 3`, no knight's tour exists at all (a well-known mathematical fact about the 3x3 board) — `solve` exhausts every possible move sequence from `(0,0)` without ever reaching `moves == 8`, so `knightTour(3)` returns an empty board.

For `n = 5`, a valid tour does exist; `knightTour(5)` returns a fully labeled `5x5` board where consecutive move numbers are always a valid knight's-move apart (verified programmatically against this constraint).

---

## Complexity

- **Time:** Exponential in the worst case (`O(8^(n²))`), since backtracking may need to try many move sequences before finding a complete tour or exhausting all possibilities — this plain (non-heuristic) version is fine for small boards but would be slow for large `n` without a smarter move-ordering heuristic (e.g. Warnsdorff's rule, not used here).
- **Space:** `O(n²)` for the board, plus `O(n²)` recursion depth in the worst case.

---

## Pattern to Remember

```text
solve(board, row, col, moves):
  board[row][col] = moves
  if moves == n*n - 1: return true
  for each of the 8 knight-move offsets:
    (newRow, newCol) = move applied
    if in bounds and board[newRow][newCol] == -1:
      if solve(board, newRow, newCol, moves+1): return true
  board[row][col] = -1   (backtrack — this path failed, unmark for other attempts)
  return false
```

### Key Idea

> **"Visit every cell exactly once via some movement rule" is the Hamiltonian-path shape of backtracking: mark on entry, try every valid next step, and unmark on the way out if no step led to full completion — the unmark step is essential, since without it a dead-end branch would permanently block a cell that a different, still-viable path might legitimately need to pass through.**
