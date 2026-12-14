#include <bits/stdc++.h>
using namespace std;

class Solution {
    public:
        void rotateCW(vector<vector<int>>& matrix) {
            int n = matrix.size();
            //transpose the matrix
            for(int i = 0; i < n; i++) {
                for(int j = i + 1; j < n; j++) {
                    swap(matrix[i][j], matrix[j][i]);
                }
            }
            //reverse each row
            for(int i = 0; i < n; i++) {
                reverse(matrix[i].begin(), matrix[i].end());
            }
        }

        void rotateCCW(vector<vector<int>>& matrix) {
            int n = matrix.size();
            //transpose the matrix
            for(int i = 0; i < n; i++) {
                for(int j = i + 1; j < n; j++) {
                    swap(matrix[i][j], matrix[j][i]);
                }
            }
            //reverse each column
            for(int j = 0; j < n; j++) {
                int top = 0, bottom = n - 1;
                while(top < bottom) {
                    swap(matrix[top][j], matrix[bottom][j]);
                    top++;
                    bottom--;
                }
            }
        }
};