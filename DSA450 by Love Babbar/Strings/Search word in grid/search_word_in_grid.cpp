#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    vector<vector<int>> searchWord(vector<vector<char>> &mat, string &word) {
        vector<vector<int>> result;
        int n = mat.size(), m = mat[0].size();
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        //start from every cell and check in all 8 directions
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                // this cell can't be the start of a match — skip just this cell (not the rest of
                // the row!) and keep checking the other columns
                if(mat[i][j] != word[0])
                    continue;

                //search a direction completely for the word, before moving to the next direction
                for(int dir = 0; dir < 8; dir++) {
                    if(solve(i, j, dx[dir], dy[dir], mat, word, n, m)) {
                        result.push_back({i, j});
                        break;
                    }
                }

            }
        }

        return result;
    }

    // checks whether `word` matches in a STRAIGHT LINE starting at (x,y), stepping by (dx,dy) each
    // character — no backtracking/visited tracking needed here, since a straight line in a fixed
    // direction never revisits a cell
    bool solve(int x, int y, int dx, int dy, vector<vector<char>> &mat, string &word, int n, int m) {
        //keep searching for the word in the given direction
        for(int k = 0; k < word.size(); k++) {
            int newX = x + k * dx;
            int newY = y + k * dy;

            //check if the new coordinates are valid
            if(newX < 0 || newX >= n || newY < 0 || newY >= m)
                return false;

            //check if the character at the new coordinates matches the character in the word
            if(mat[newX][newY] != word[k])
                return false;
        }

        return true; //everything matched, return true
    }
};