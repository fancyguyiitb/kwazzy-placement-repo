#include <bits/stdc++.h>
using namespace std;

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