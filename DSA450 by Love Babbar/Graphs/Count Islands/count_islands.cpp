#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    int countIslands(vector<vector<char>>& grid) {
        //each cell having 'L' is a land and 'W' is water
        //two land cells are connected if they are adjacent to each other horizontally, vertically or diagonally
        //an island is one connected component of land cells
        int n = grid.size();
        int m = grid[0].size();
        vector<vector<int>> visited(n, vector<int>(m, 0));

        int ans = 0;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                //if cell is land, and not visited, it is a new island
                if(grid[i][j] == 'L' && visited[i][j] == 0) {
                    ans++;
                    solveRec(i, j, n, m, grid, visited);
                }
            }
        }

        return ans;
    }

    //It should explore the entire island connected to (i, j).
    void solveRec(int i, int j, int n, int m, vector<vector<char>>& grid, vector<vector<int>> &visited) {
        //base cases: return if out of bounds, already visited or water cell
        if(i < 0 || i >= n || j < 0 || j >= m || visited[i][j] == 1 || grid[i][j] == 'W')
            return;

        //mark the current cell as visited
        visited[i][j] = 1;

        //explore all 8 directions, to mark entire island connected to (i, j)
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for(int k=0; k<8; k++) {
            solveRec(i + dx[k], j + dy[k], n, m, grid, visited);
        }

    }

};