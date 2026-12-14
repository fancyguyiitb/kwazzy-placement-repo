#include <bits/stdc++.h>
using namespace std;
class Solution {
  public:
    // Kirchhoff’s Theorem works by converting the graph into a matrix form that captures how nodes are connected. This matrix (called the Laplacian matrix) represents the structure of the graph, and its determinant (cofactor) gives the total number of spanning trees.
    int countSpanTree(int n, vector<vector<int>>& edges) {
        //create adj list
        vector<vector<int>> adj(n);
        for (auto edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        //Convert the adjacency matrix into the Laplacian matrix which is achieved using the following steps:
        //1. Replace all the diagonal elements with the degree of nodes. For eg. element at (1, 1) position of adjacency matrix will be replaced by the degree of node 1, element, i,e., L[i][i] = degree of node i
        //2. Replace all non-diagonal 1's with -1.  L[i][j] = -1 if there is an edge between i and j,  L[i][j] remains 0 otherwise
        vector<vector<int>> laplacian(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            laplacian[i][i] = adj[i].size();
            for (auto j : adj[i]) {
                laplacian[i][j] = -1;
            }
        }
        //Remove any one row and one column from the Laplacian matrix. For example, remove the first row and first column. The cofactor value is the same for any row and column removed, so you can choose any.
        vector<vector<int>> reducedLaplacian(n - 1, vector<int>(n - 1, 0));
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                reducedLaplacian[i - 1][j - 1] = laplacian[i][j];
            }
        }

        //Find the determinant (cofactor) of the resulting matrix. This value gives the total number of spanning trees.
        //The determinant remains the same regardless of which row and column are removed.
        return determinant(reducedLaplacian);
    }

    int determinant(vector<vector<int>>& matrix) {
        int n = matrix.size();
        if (n == 1) return matrix[0][0];
        if (n == 2) return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];

        int det = 0;
        for (int j = 0; j < n; j++) {
            vector<vector<int>> subMatrix(n - 1, vector<int>(n - 1));
            for (int i = 1; i < n; i++) {
                int colIndex = 0;
                for (int k = 0; k < n; k++) {
                    if (k == j) continue;
                    subMatrix[i - 1][colIndex++] = matrix[i][k];
                }
            }
            det += (j % 2 == 0 ? 1 : -1) * matrix[0][j] * determinant(subMatrix);
        }
        return det;
    }
};