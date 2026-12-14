#include <bits/stdc++.h>
using namespace std;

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