# Rat in a Maze

## Problem

Given an `n x n` maze (`1` = open cell, `0` = wall/blocked), find all paths from the top-left corner `(0,0)` to the bottom-right corner `(n-1, n-1)`, where the rat can move Down, Left, Right, or Up (but never onto a blocked cell, outside the grid, or onto a cell already used in the current path). Return the paths as strings of moves (`D`, `L`, `R`, `U`), sorted lexicographically.

Example:

```text
maze:
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1
→ paths: ["DDRDRR", "DRDDRR"]
```

---

## Intuition

Classic backtracking: from the current cell, try every direction. For each direction that leads to a valid, not-yet-visited, open cell, recurse into it with that move appended to the path so far; once the recursive call returns (whether or not it found the goal down that branch), undo the visited mark so sibling branches can reconsider this cell if they reach it by a different route. Mark-then-recurse-then-unmark is the essence of backtracking: it lets the same cell be explored multiple times across different candidate paths, while still preventing a single path from looping back on itself.

The move order `D, L, R, U` isn't arbitrary — since `D < L < R < U` alphabetically, and backtracking fully explores (and appends to `ans`) every path down one branch before even starting the next, the collected paths come out of `ans` in lexicographically sorted order automatically.

---

## Approach

**`solve(x, y, path, ans, vis, maze, n)`**:

1. Base case: reached `(n-1, n-1)` → append `path` to `ans`, return.
2. Mark `(x, y)` visited.
3. For each direction `D, L, R, U` (in that order): if the resulting cell is safe (`isSafe`), recurse with that move appended to `path`.
4. **Backtrack:** unmark `(x, y)` before returning, so other paths can pass through this cell.

**`isSafe(newx, newy, vis, maze, n)`** — checks the new cell is in-bounds, not already visited (on the current path), and not a wall (`maze[newx][newy] != 0`).

**`ratInMaze(maze)`** — handles the edge case where the start cell itself is blocked, then kicks off `solve` from `(0,0)`.

---

## Code

```cpp
class Solution {
  public:
    // Explores moves in D, L, R, U order (not an arbitrary choice): since D < L < R < U
    // alphabetically, and backtracking fully explores one branch before starting the next,
    // paths come out of `ans` in lexicographically sorted order for free — no separate sort step
    // needed to match the usual expected output format for this problem.
    vector<string> ratInMaze(vector<vector<int>>& maze) {
        if(maze[0][0] == 0)
            return {};
            
        int n = maze.size();
        vector<string> ans;
        string path = "";
        vector<vector<bool>> vis(n, vector<bool>(n, false));
        solve(0, 0, path, ans, vis, maze, n);
        
        return ans;
    }
    
    // Standard backtracking: try every direction from (x,y), recursing into each one that's
    // "safe" (in bounds, not a wall, not already on the current path), then undo the visited
    // mark before returning so other branches can reuse this cell.
    void solve(int x, int y, string path, vector<string> &ans, vector<vector<bool>> &vis, vector<vector<int>>& maze, int n) {
        //base case
        if(x == n-1 && y == n-1) {
            ans.push_back(path);
            return;
        }
        
        //mark as visited
        vis[x][y] = true;
        
        //D
        if(isSafe(x + 1, y, vis, maze, n))
            solve(x + 1, y, path + "D", ans, vis, maze, n);
        
        //L
        if(isSafe(x, y - 1, vis, maze, n))
            solve(x, y - 1, path + "L", ans, vis, maze, n);
        
        //R
        if(isSafe(x, y + 1, vis, maze, n))
            solve(x, y + 1, path + "R", ans, vis, maze, n);
        
        //U
        if(isSafe(x - 1, y, vis, maze, n))
            solve(x - 1, y, path + "U", ans, vis, maze, n);
        
        //backtrack: mark as false
        vis[x][y] = false;
    }
    
    bool isSafe(int newx, int newy, vector<vector<bool>> &vis, vector<vector<int>>& maze, int n) {
        return (
            (newx >= 0 && newx < n) &&
            (newy >= 0 && newy < n) &&
            vis[newx][newy] != true &&
            maze[newx][newy] != 0
            );
    }
};
```

---

## Example

Consider:

```text
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1
```

```text
solve(0,0,""): mark (0,0) visited
  D: (1,0) safe -> solve(1,0,"D")
    mark (1,0); D:(2,0) safe -> solve(2,0,"DD")
      mark (2,0); D:(3,0) is a wall (0) -> skip
                  L: out of bounds -> skip
                  R: (2,1) safe -> solve(2,1,"DDR")
                    mark (2,1); D:(3,1) safe -> solve(3,1,"DDRD")
                      mark (3,1); D: out of bounds; L:(3,0) wall; R:(3,2) safe -> solve(3,2,"DDRDR")
                        mark (3,2); R:(3,3) safe -> solve(3,3,"DDRDRR")
                          -> reached goal! ans=["DDRDRR"]
                        unmark (3,2)
                      unmark (3,1)
                    (other directions from (2,1) explored and backtracked...)
                  unmark (2,1)
      unmark (2,0)
    (continuing exploration eventually also finds "DRDDRR" via a different branch)
  unmark (1,0)
```

Final result: **`["DDRDRR", "DRDDRR"]`**, matching the classic expected output for this maze.

---

## Complexity

- **Time:** `O(4^(n²))` worst case — at every cell, up to 4 directions are tried, across up to `n²` cells (exponential, as is typical for exhaustive path-enumeration backtracking).
- **Space:** `O(n²)` for the visited grid, plus `O(n²)` recursion depth and path-string length in the worst case.

---

## Pattern to Remember

```text
solve(x, y, path):
  if (x,y) == goal: ans.push(path); return
  vis[x][y] = true
  for each direction d in a FIXED order:
    if isSafe(move in direction d):
      solve(new x, new y, path + d)
  vis[x][y] = false   (backtrack — unmark so other paths can reuse this cell)
```

### Key Idea

> **Backtracking's "mark, recurse into every option, then unmark" pattern is what allows a single cell to participate in many different valid paths while still preventing any ONE path from revisiting itself — and choosing the direction-exploration order to match the desired output order (here, alphabetically) sidesteps the need for a separate sort step entirely.**
