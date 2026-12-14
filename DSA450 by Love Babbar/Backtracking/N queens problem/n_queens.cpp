#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<vector<int>> nQueen(int n) {
        //place a queen in each row of a column, rest recursion will solve
        
        int n = maze.size();
        vector<vector<int>> board(n, vector<int>(n, 0));
        vector<vector<int>> ans;
        
        //start placing queens from column 0
        solve(0, ans, board, n);

        return ans;
    }
    
    void addAnswer(vector<vector<int>>& board, vector<vector<int>> &ans, int n) {
        for(int i=0; i < n; i++) {
            vector<int> temp(n);
            for(int j = 0; j < n; j++) {
                if(board[i][j] == 1) {
                    temp.push_back(j + 1);
                    break;
                }
            }
            
            ans.push_back(temp);
        }
        
        return ans;
    }
    
    void solve(int col, vector<vector<int>> &ans, vector<vector<int>>& board, int n) {
        //base case: al columns exhausted, add answer and return
        if(col == n) {
            addAnswer(board, ans, n);
            return;
        }

        //try keeping queens on each row of the column
        for(int i=0; i < n; i++) {
            if(isSafe(i, col, board, n)) {
                //place a queem here
                board[i][col] = 1;
                
                //recursively solve rest, since a row can have only 1 queen
                solve(col + 1, ans, board, n);
                
                //backtrack: remove queen
                board[i][col] = 0;
            }
        }
        
    }

    bool isSafe(int row, int col, vector<vector<int>>& board, int n) {
        //there should be no queen in this whole row, upper left diagnonal and bottom left diagonal
        
        //check current row
        int x = row, y = col;
        while(y >= 0) {
            if(board[row][y] == 1)
                return false;
                
            --y;
        }
        
        //check upper left diagonal row
        int x = row, y = col;
        while(x >= 0 && y >= 0) {
            if(board[x][y] == 1)
                return false;
            --x;    
            --y;
        }
        
        //check lower left diagonal row
        int x = row, y = col;
        while(x < n && y >= 0) {
            if(board[x][y] == 1)
                return false;
            ++x;    
            --y;
        }
        
        //no conflict, return true
        return true;
        
    }
};