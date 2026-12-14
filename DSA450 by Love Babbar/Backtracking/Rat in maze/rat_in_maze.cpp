#include <bits/stdc++.h>
using namespace std;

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