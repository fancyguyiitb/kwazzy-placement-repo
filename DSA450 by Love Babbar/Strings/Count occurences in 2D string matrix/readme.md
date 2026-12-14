# Count Occurrences of a Word in a 2D Character Matrix

## Problem

Given a 2D character matrix `mat` and a string `word`, count the number of distinct paths through the grid that spell out `word` — moving one cell at a time in any of the 4 directions (up/down/left/right), **turning freely** at each step, and never reusing a cell within the same path.

Examples:

```text
mat = [['a','b'],
       ['b','c']]
word = "ab"
→ 2   (two distinct 2-cell paths: (0,0)->(0,1) and (0,0)->(1,0), both spelling "ab")
```

---

## Intuition

This is a **backtracking / DFS** search, similar in spirit to the classic "Word Search" problem, but **counting every valid path** instead of stopping at the first one found. Try starting the search from every cell in the grid; from each partial match, explore all 4 neighboring directions, extending the match one character at a time, and backtrack (un-mark the cell as visited) once a branch is fully explored — so the same cell can be reused by a *different* path, just not twice within the *same* path.

---

## Approach

**`countOccurrence(mat, word)`:**

1. For every cell `(i, j)` in the grid, kick off a search: `solve(i, j, 0, mat, word, count, visited)`.
2. A single `visited` matrix is shared across all starting cells. This is safe because `solve`'s backtracking step (`visited[i][j] = false` at the end) unconditionally restores every cell it marked before returning — so by the time one top-level call finishes, `visited` is guaranteed back to all-`false` before the next starting cell is tried.

**`solve(i, j, index, mat, word, count, visited)`:**

1. If `mat[i][j] != word[index]`, this path doesn't match here — return immediately (nothing was marked visited, so no cleanup needed).
2. Advance `index`. If `index == word.length()`, the entire word has been matched along this path — increment `count` and return.
3. Otherwise, mark the current cell `visited[i][j] = true`, then try recursing into each of the 4 neighboring directions (only if `isSafe` — in bounds and not already visited within this path).
4. After trying all 4 directions, **backtrack**: `visited[i][j] = false`, so this cell becomes available again for other paths (e.g. ones starting from a different cell, or exploring a different direction earlier in the same search).

**`isSafe(i, j, mat, visited)`:** in-bounds and not already visited (within the current path).

---

## Code

```cpp
class Solution {
public:
    // Counts every distinct "snake path" (4-directionally connected, turns allowed at each step,
    // no cell reused within a single path) that spells out `word`, starting the search from every
    // cell in the grid. A single shared `visited` matrix is reused across all starting cells: this
    // is safe because solve()'s backtracking (visited[i][j] = false at the end) unconditionally
    // restores every cell it marked before returning, so by the time one top-level call finishes,
    // `visited` is back to all-false for the next starting cell.
    int countOccurrence(vector<vector<char>> &mat, string &word) {
        int count = 0, n = mat.size(), m = mat[0].size();
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        //start from each cell and search in all directions
        for(int i=0; i < n; i++) {
            for(int j=0; j < m; j++) {
                solve(i, j, 0, mat, word, count, visited);
            }
        }
        return count;
    }

    void solve(int i, int j, int index, vector<vector<char>> &mat, string &word, int &count, vector<vector<bool>> &visited) {
        //if curr index doesnt match, return
        if(mat[i][j] != word[index])
            return;

        index++; //current index matches, move to next index

        //if all chars matched
        if(index == word.length()) {
            count++;
            return;
        }

        // only mark visited once we know this cell is genuinely part of an in-progress match (not
        // marked on an immediate mismatch above, and not needed for a single-character word, which
        // already returned above) — this keeps the mark/unmark pairing always balanced
        visited[i][j] = true;

        if(isSafe(i + 1, j, mat, visited))
            solve(i + 1, j, index, mat, word, count, visited);
        if(isSafe(i - 1, j, mat, visited))
            solve(i - 1, j, index, mat, word, count, visited);
        if(isSafe(i, j + 1, mat, visited))
            solve(i, j + 1, index, mat, word, count, visited);
        if(isSafe(i, j - 1, mat, visited))
            solve(i, j - 1, index, mat, word, count, visited);

        visited[i][j] = false; //backtrack: let this cell be used again by sibling/other paths
    }

    bool isSafe(int i, int j, vector<vector<char>> &mat, vector<vector<bool>> &visited) {
        return (i >= 0 && i < mat.size() && j >= 0 && j < mat[0].size() && !visited[i][j]);
    }
};
```

---

## Example

Consider `mat = [['a','b'],['b','c']]`, `word = "ab"`:

```text
start (0,0)='a': matches word[0]. index=1 (not done yet). mark visited[0][0]=true
  try down (1,0)='b': matches word[1]. index=2==len -> count++ (count=1)
  try up (-1,0): out of bounds -> skip
  try right (0,1)='b': matches word[1]. index=2==len -> count++ (count=2)
  try left (0,-1): out of bounds -> skip
  unmark visited[0][0]=false

start (0,1)='b': doesn't match word[0]='a' -> return, no count
start (1,0)='b': doesn't match word[0]='a' -> return, no count
start (1,1)='c': doesn't match word[0]='a' -> return, no count
```

`countOccurrence` returns **2** — the paths `(0,0)->(1,0)` and `(0,0)->(0,1)`, both spelling `"ab"`.

---

## Complexity

- **Time:** `O(n*m*4^L)` worst case, where `L = word.length()` — from every one of the `n*m` starting cells, the DFS branches up to 4 ways at each of the `L` characters.
- **Space:** `O(n*m)` for the `visited` matrix, plus `O(L)` recursion depth.

---

## Pattern to Remember

```text
for every cell (i,j):
  solve(i, j, 0):
    mat[i][j] != word[index]: return
    index++
    index == len(word): count++; return
    mark visited; try all 4 neighbors; unmark visited (backtrack)
```

### Key Idea

> **Counting *every* valid path (instead of stopping at the first, as in existence-only "Word Search") just means removing the early-return-on-success — the DFS/backtracking structure itself stays identical, since exploring all branches and correctly un-marking visited cells on the way back out is what backtracking already does.**
