#include <bits/stdc++.h>
using namespace std;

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