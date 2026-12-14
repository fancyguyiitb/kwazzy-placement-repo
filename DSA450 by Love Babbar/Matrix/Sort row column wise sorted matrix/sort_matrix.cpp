#include <bits/stdc++.h>
using namespace std;

class Solution {
  public:
    // NOTE: this is a brute-force flatten+sort — it doesn't exploit the fact that the input matrix
    // is already sorted along both rows and columns. That structure would allow an O(n^2) merge-
    // based approach (repeatedly merging sorted rows/columns), versus this O(n^2 log n) full sort.
    // Still correct either way: flattening and sorting produces a row-major-sorted matrix regardless
    // of how the input was originally arranged.
    vector<vector<int>> sortedMatrix(vector<vector<int>>& mat) {
        // create a vector to store all elements of the matrix
        vector<int> temp;
        for(int i=0; i<mat.size(); i++) {
            for(int j=0; j<mat[0].size(); j++) {
                temp.push_back(mat[i][j]);
            }
        }

        //sort the vector
        sort(temp.begin(), temp.end());

        //put the sorted elements back into the matrix
        int k = 0;
        for(int i=0; i<mat.size(); i++) {
            for(int j=0; j<mat[0].size(); j++) {
                mat[i][j] = temp[k++];
            }
        }

        return mat;
    }
};