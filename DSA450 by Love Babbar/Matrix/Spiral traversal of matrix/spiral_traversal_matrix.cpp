#include <bits/stdc++.h>
using namespace std;

// Spiral order traversal of an n x m matrix (clockwise, starting top-left).
// Idea: keep 4 boundaries (top, bottom, left, right). Each lap walks
// right -> down -> left -> up along the outer layer, shrinking one boundary after each side.
// Time: O(n * m), Space: O(1) extra (excluding the output)
class Solution {
  public:
    vector<int> spirallyTraverse(vector<vector<int>> &mat) {
        vector<int> ans;
        int n = mat.size(), m = mat[0].size();
        int top = 0, bottom = n-1, left = 0, right = m-1;

        while(top <= bottom && left <= right) {
            //go right along the top row
            for(int i = left; i <= right; i++) {
                ans.push_back(mat[top][i]);
            }
            //increment top, since we have finished this row
            top++;

            //go down the right column (inclusive of bottom, else the bottom-right corner is skipped)
            for(int i = top; i <= bottom; i++) {
                ans.push_back(mat[i][right]);
            }
            //decrement right, since we have finished this column
            right--;

            //only if a row is still left, else a single remaining row would be printed twice
            if(top <= bottom) {
                //go left along the bottom row
                for(int i = right; i >= left; i--) {
                    ans.push_back(mat[bottom][i]);
                }
                //decrement bottom, since we have finished this row
                bottom--;
            }
            //only if a column is still left, else a single remaining column would be printed twice
            if(left <= right) {
                //go up the left column (inclusive of top, else the top-left cell of the next layer's column is skipped)
                for(int i = bottom; i >= top; i--) {
                    ans.push_back(mat[i][left]);
                }
                //increment left, since we have finished this column
                left++;
            }
        }
        return ans;
    }
};
