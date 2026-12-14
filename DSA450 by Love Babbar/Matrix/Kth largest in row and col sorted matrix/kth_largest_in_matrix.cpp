#include <bits/stdc++.h>
using namespace std;

// Kth smallest element in an n x n matrix where every row and every column is sorted.
// Idea: binary search on the VALUE range [mat[0][0], mat[n-1][n-1]], not on indices.
// For a guess mid, count how many elements are <= mid. The answer is the smallest
// value whose count is >= k.
// Time: O(n * log(max - min)), Space: O(1)
class Solution {
  public:
    int kthSmallest(vector<vector<int>> &mat, int k) {
        int n = mat.size();
        //smallest element is top-left, largest is bottom-right
        int low = mat[0][0], high = mat[n-1][n-1];

        while(low <= high) {
            int mid = low + (high - low) / 2;

            //how many elements in the matrix are <= mid
            int cnt = countLessThanOrEqual(mat, mid);

            //too few elements <= mid, so the answer must be bigger
            if(cnt < k)
                low = mid + 1;
            //mid might be the answer, try to find a smaller value that also works
            else
                high = mid - 1;
        }

        //low ends at the smallest value with count >= k, which is always a real matrix element
        return low;
    }

    //staircase walk from bottom-left corner: O(n + m)
    int countLessThanOrEqual(vector<vector<int>> &mat, int target) {
        int ans = 0;
        int row = mat.size() - 1, col = 0;

        while(row >= 0 && col < mat[0].size()) {
            if(mat[row][col] <= target) {
                //columns are sorted, so everything above this cell (rows 0..row) is also <= target
                ans += row + 1;
                col++;
            }
            else
                //this cell is too big, and so is everything below it; move up to smaller values
                row--;
        }

        return ans;
    }
};
