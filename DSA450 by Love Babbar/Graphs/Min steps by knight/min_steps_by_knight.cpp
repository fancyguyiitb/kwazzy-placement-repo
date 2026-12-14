#include <bits/stdc++.h>
class Solution {
  public:
    int minStepToReachTarget(vector<int>& knightPos, vector<int>& targetPos, int n) {
        int startRow = knightPos[0] - 1;
        int startCol = knightPos[1] - 1;
        int targetRow = targetPos[0] - 1;
        int targetCol = targetPos[1] - 1;

        //we can get there via backtracking using dfs, but dfs doesnt guarantee the shortest path, so we will use bfs
        queue<pair<int, int>> q;
        vector<vector<int>> visited(n, vector<int>(n, 0));
        visited[startRow][startCol] = 1;
        int moves = 0;

        //<row, col>, moves
        queue<pair<pair<int, int>, int>> q;
        // {row, col, moves}

        q.push({{startRow, startCol}, 0});
        visited[startRow][startCol] = 1;

         //all possible moves of knight
        int dx[] = {-2, -2, 2, 2, -1, -1, 1, 1};
        int dy[] = {-1, 1, -1, 1, -2, 2, -2, 2};

        while(!q.empty()) {

            auto curr = q.front();
            q.pop();

            //extract the current position and moves
            int row = curr.first.first;
            int col = curr.first.second;
            int moves = curr.second;

            if(row == targetRow && col == targetCol)
                return moves;

            //all possible moves of knight
            for(int k = 0; k < 8; k++) {

                int newRow = row + dx[k];
                int newCol = col + dy[k];

                if(isSafe(newRow, newCol, n, visited)) {

                    visited[newRow][newCol] = 1;

                    q.push({
                        {newRow, newCol},
                        moves + 1
                    });
                }
            }
        }
        return -1; //if target is not reachable
    }

    void solveDfs(int row, int col, int targetRow, int targetCol, int n, vector<vector<int>> &visited, int moves, int &ans) {
        //target reached
        if(row == targetRow && col == targetCol) {
            ans = min(ans, moves);
            return;
        }

        //marking the cell as visited
        visited[row][col] = 1;

        //all possible moves of knight
        int dx[] = {-2, -2, 2, 2, -1, -1, 1, 1};
        int dy[] = {-1, 1, -1, 1, -2, 2, -2, 2};

        for(int k = 0; k < 8; k++) {
            int newRow = row + dx[k];
            int newCol = col + dy[k];

            if(isSafe(newRow, newCol, n, visited)) {
                solveDfs(newRow, newCol, targetRow, targetCol, n, visited, moves + 1, ans);
            }
        }        
    }

    bool isSafe(int row, int col, int n, vector<vector<int>> &visited) {
        if(row >= 0 && row < n && col >= 0 && col < n && visited[row][col] == 0) {
            return true;
        }
        return false;
    }
};