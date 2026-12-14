# Sort a Row- and Column-Wise Sorted Matrix

## Problem

Given an `n x n` matrix where every row is sorted left-to-right and every column is sorted top-to-bottom, rearrange its elements so that reading it **row-major** (row by row, left to right) visits every element in fully sorted order.

Examples:

```text
mat = [[10, 20, 30, 40],
       [15, 25, 35, 45],
       [27, 29, 37, 48],
       [32, 33, 39, 50]]
→   [[10, 15, 20, 25],
     [27, 29, 30, 32],
     [33, 35, 37, 39],
     [40, 45, 48, 50]]
```

---

## Intuition

The simplest possible approach also happens to be correct here: pull every element out into a flat list, sort that list, and pour the sorted values back into the matrix in row-major order. This works regardless of whether the input matrix had any particular structure — sorting a flat list and refilling row-major always produces a matrix whose row-major reading is sorted.

The row-and-column-sortedness of the *input* is a hint toward a smarter `O(n^2)` merge-based approach (repeatedly merging sorted rows or columns, similar in spirit to merging `k` sorted lists), but it isn't required for correctness — this implementation ignores that structure and just does a full sort, which is simpler to reason about at the cost of an extra `log n` factor.

---

## Approach

1. **Flatten**: copy every element of `mat` into a 1D vector `temp`, scanning row by row.
2. **Sort** `temp` in ascending order.
3. **Refill**: write `temp`'s values back into `mat`, row by row, in the same row-major order they were read out — so `temp[0]` goes to `mat[0][0]`, `temp[1]` to `mat[0][1]`, and so on.
4. Return the modified `mat`.

---

## Code

```cpp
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
```

---

## Example

Consider `mat = [[3,1],[2,4]]` (`2x2`):

```text
Flatten (row-major): temp = [3, 1, 2, 4]
Sort:                temp = [1, 2, 3, 4]
Refill (row-major):
  mat[0][0]=temp[0]=1, mat[0][1]=temp[1]=2
  mat[1][0]=temp[2]=3, mat[1][1]=temp[3]=4
```

Result: `mat = [[1,2],[3,4]]` — reading row-major gives `1,2,3,4`, fully sorted.

---

## Complexity

- **Time:** `O(n^2 log n)` for an `n x n` matrix — dominated by sorting the `n^2` flattened elements.
- **Space:** `O(n^2)` for the flattened `temp` vector.

---

## Pattern to Remember

```text
flatten matrix row-major into a list
sort the list
refill the matrix row-major from the sorted list
```

### Key Idea

> **"Rearrange into sorted order" almost always has a trivially-correct brute-force solution — flatten, sort, refill — which is worth reaching for first even when the problem hints at exploitable structure (like pre-sorted rows/columns here), since the structure only matters for improving efficiency, not for correctness.**
