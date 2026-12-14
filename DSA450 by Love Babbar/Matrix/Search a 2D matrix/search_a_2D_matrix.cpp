#include <bits/stdc++.h>
using namespace std;

// Search a target in an n x m matrix where each row is sorted and the first element
// of every row is greater than the last element of the previous row (LeetCode 74).
// Idea: read row by row, the matrix is one sorted array of n*m elements, so binary search
// over virtual indices 0..n*m-1 and map each index back to (row, col).
// Time: O(log(n * m)), Space: O(1)
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size(), m = matrix[0].size();
        //search space: positions in the flattened (row-major) array
        int low = 0, high = n * m - 1;

        while(low <= high) {
            int mid = low + (high - low) / 2;

            //convert 1D index to 2D: every row holds m elements
            int row = mid / m, col = mid % m;

            if(matrix[row][col] == target) {
                return true;
            }
            //target lies to the right in the flattened array
            else if(matrix[row][col] < target) {
                low = mid + 1;
            }
            //target lies to the left in the flattened array
            else {
                high = mid - 1;
            }
        }
        return false;
    }
};
