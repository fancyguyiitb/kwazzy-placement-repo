# Kirchhoff's Theorem (Count Spanning Trees)

## Problem

Given an undirected graph with `n` nodes and a list of `edges`, count the **total number of distinct spanning trees** of the graph.

Examples:

```text
n = 4, edges = [[0,1],[1,2],[2,3],[3,0],[0,2]]  → 8
n = 3, edges = [[0,1],[1,2],[0,2]]              → 3   (a triangle has 3 spanning trees)
```

---

## Intuition

Kirchhoff's (Matrix-Tree) Theorem converts a purely combinatorial question — "how many spanning trees does this graph have?" — into a linear algebra computation. It works by building the **Laplacian matrix** `L = D - A` (degree matrix minus adjacency matrix), then showing that the **determinant of any cofactor** of `L` (delete any one row and the corresponding column) equals the number of spanning trees. This avoids enumerating trees entirely — no search, no recursion over subsets, just one determinant computation.

---

## Approach

1. **Build the adjacency list** from `edges` (undirected, so both directions are added).
2. **Build the Laplacian matrix** `laplacian[n][n]`:
   - Diagonal: `laplacian[i][i] = degree of node i` (size of `adj[i]`).
   - Off-diagonal: `laplacian[i][j] = -1` for every edge `(i, j)`, `0` otherwise.
3. **Delete one row and the corresponding column** (row/column `0` here) to get `reducedLaplacian`, an `(n-1) × (n-1)` matrix. The theorem guarantees the result is the same no matter which row/column is removed.
4. **Compute the determinant** of `reducedLaplacian` via cofactor expansion along the first row — this value is exactly the number of spanning trees.

**`determinant(matrix)`** (recursive cofactor expansion):

1. Base case `n == 1`: return the single entry.
2. Base case `n == 2`: return `ad - bc` directly.
3. Otherwise, expand along row `0`: for each column `j`, build the `(n-1) × (n-1)` submatrix obtained by deleting row `0` and column `j`, and accumulate `(-1)^j * matrix[0][j] * determinant(subMatrix)`.

---

## Code

```cpp
class Solution {
  public:
    // Kirchhoff's Theorem works by converting the graph into a matrix form that captures how nodes are connected.
    // This matrix (called the Laplacian matrix) represents the structure of the graph, and its determinant
    // (cofactor) gives the total number of spanning trees.
    int countSpanTree(int n, vector<vector<int>>& edges) {
        // create adj list
        vector<vector<int>> adj(n);
        for (auto edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }
        // Convert the adjacency matrix into the Laplacian matrix which is achieved using the following steps:
        // 1. Replace all the diagonal elements with the degree of nodes. For eg. element at (1, 1) position of
        //    adjacency matrix will be replaced by the degree of node 1, i.e., L[i][i] = degree of node i
        // 2. Replace all non-diagonal 1's with -1. L[i][j] = -1 if there is an edge between i and j, else 0
        vector<vector<int>> laplacian(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            laplacian[i][i] = adj[i].size();
            for (auto j : adj[i]) {
                laplacian[i][j] = -1;
            }
        }
        // Remove any one row and one column from the Laplacian matrix. For example, remove the first row and
        // first column. The cofactor value is the same for any row and column removed, so you can choose any.
        vector<vector<int>> reducedLaplacian(n - 1, vector<int>(n - 1, 0));
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                reducedLaplacian[i - 1][j - 1] = laplacian[i][j];
            }
        }

        // Find the determinant (cofactor) of the resulting matrix. This value gives the total number of
        // spanning trees. The determinant remains the same regardless of which row and column are removed.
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
```

---

## Example

Consider a triangle: `n = 3`, `edges = [[0,1],[1,2],[0,2]]` (every node has degree 2).

```text
Adjacency list: adj[0]=[1,2], adj[1]=[0,2], adj[2]=[0,1]

Laplacian:
       0   1   2
  0 [  2  -1  -1 ]
  1 [ -1   2  -1 ]
  2 [ -1  -1   2 ]

Delete row 0, column 0 → reducedLaplacian:
       1   2
  1 [  2  -1 ]
  2 [ -1   2 ]

determinant = 2*2 - (-1)*(-1) = 4 - 1 = 3
```

`countSpanTree` returns **3** — matching the 3 spanning trees of a triangle (remove any one of its 3 edges).

---

## Complexity

- **Time:** `O(n^3)` for building the Laplacian and reduced matrix, `O(n!)` for the naive recursive cofactor-expansion determinant (each level spawns `n` subproblems of size `n-1`) — acceptable for small `n`; an `O(n^3)` Gaussian-elimination determinant would scale better for larger graphs.
- **Space:** `O(n^2)` for the Laplacian/reduced matrices, plus `O(n^2)` per level of recursion for submatrices in `determinant`.

---

## Pattern to Remember

```text
Laplacian L = D - A   (D = degree matrix, A = adjacency matrix)
number of spanning trees = determinant of any (n-1)x(n-1) cofactor of L
  (delete any one row i and the same column i — result is independent of the choice)
```

### Key Idea

> **A combinatorial counting problem (spanning trees) can sometimes be solved exactly by a single algebraic computation (a determinant) instead of any search — Kirchhoff's Theorem is the classic bridge between graph structure and linear algebra.**
