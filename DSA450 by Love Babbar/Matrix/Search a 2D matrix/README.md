# Search a 2D Matrix

Given an `n × m` matrix where:
1. every row is sorted in ascending order, and
2. the first element of each row is greater than the last element of the previous row,

return whether `target` is in the matrix. (LeetCode 74)

The solution runs **one** binary search over the whole matrix, treating it as a flattened sorted array.

## Class: `Solution`

| Member | Description |
|---|---|
| `bool searchMatrix(vector<vector<int>>& matrix, int target)` | Binary searches the virtual indices `0 … n·m − 1` and converts each `mid` back into `(row, col)`. |

## Approach

Because of property 2, reading the matrix row by row gives **one fully sorted array** of length `n · m`:
```
[[ 1,  3,  5,  7],
 [10, 11, 16, 20],     →   1 3 5 7 10 11 16 20 23 30 34 60
 [23, 30, 34, 60]]         0 1 2 3  4  5  6  7  8  9 10 11
```
The flattened array is never built. Each virtual index is mapped back to a matrix cell:
```
row = idx / m        (every row holds m elements)
col = idx % m
```
After that, it's a standard binary search: compare `matrix[row][col]` with `target` and discard half of the range.

## Dry run

Same matrix, `n = 3, m = 4`.

**target = 16 (found)**

| low | high | mid | (row, col) | value | action |
|---|---|---|---|---|---|
| 0 | 11 | 5 | (1, 1) | 11 | `11 < 16` → low = 6 |
| 6 | 11 | 8 | (2, 0) | 23 | `23 > 16` → high = 7 |
| 6 | 7 | 6 | (1, 2) | 16 | match → **true** |

**target = 13 (not found)**

| low | high | mid | (row, col) | value | action |
|---|---|---|---|---|---|
| 0 | 11 | 5 | (1, 1) | 11 | `11 < 13` → low = 6 |
| 6 | 11 | 8 | (2, 0) | 23 | `23 > 13` → high = 7 |
| 6 | 7 | 6 | (1, 2) | 16 | `16 > 13` → high = 5 |

`low = 6 > high = 5`, so the function returns **false**.

## Complexity
- **Time:** O(log(n · m)) = O(log n + log m)
- **Space:** O(1)

## Related: rows and columns sorted, but rows don't continue each other
If you only know that each row and each column is sorted (LeetCode 240, e.g. `[[1,4],[2,5]]`), the matrix does **not** flatten into a sorted array, so this method breaks. Use the **staircase search** instead. Start at the top-right cell: if the value is bigger than `target`, move left; if it's smaller, move down. That takes O(n + m). It is the same walk used for counting in [Kth largest in row and col sorted matrix](../Kth%20largest%20in%20row%20and%20col%20sorted%20matrix/README.md).

## Notes
- `n * m` can overflow `int` for very large matrices (above about 2.1 × 10⁹ cells). That can't happen under LeetCode's limits (`n, m ≤ 100`).
- The original file had a typo, `matriz.size()`, that stopped it from compiling. It's now `matrix.size()`. The fixed version was tested on hits, misses, the first and last elements, values outside the range, and a 1×1 matrix.
