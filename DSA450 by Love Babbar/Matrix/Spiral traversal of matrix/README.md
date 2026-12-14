# Spiral Traversal of a Matrix

Given an `n × m` matrix, return its elements in **clockwise spiral order**, starting from the top-left cell. The solution peels the matrix layer by layer using four shrinking boundaries.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> spirallyTraverse(vector<vector<int>> &mat)` | Walks right → down → left → up around the current outer layer, shrinking the matching boundary after each side, until the boundaries cross. |

## Approach

Keep four boundaries marking the part of the matrix not yet visited:
```
top = 0, bottom = n-1, left = 0, right = m-1
```
While `top <= bottom && left <= right`, walk one lap:

| Side | Cells visited | Then |
|---|---|---|
| **Right** | `mat[top][left … right]` | `top++` |
| **Down** | `mat[top … bottom][right]` | `right--` |
| **Left** *(only if `top <= bottom`)* | `mat[bottom][right … left]` | `bottom--` |
| **Up** *(only if `left <= right`)* | `mat[bottom … top][left]` | `left++` |

All four ranges are **inclusive**. Each side starts from the boundary that the previous side just moved, so corner cells aren't visited twice.

### Why the two `if` guards?
After going right and down, the remaining area might be a single row or a single column:
- If only one row was left, going right already covered it. Without `if(top <= bottom)`, going left would add the same row again in reverse.
- If only one column was left, going down already covered it. Without `if(left <= right)`, going up would add it again.

## Dry run

```
mat = [[ 1,  2,  3,  4],
       [ 5,  6,  7,  8],
       [ 9, 10, 11, 12]]
```

| Lap | Boundaries (t, b, l, r) | Right | Down | Left | Up |
|---|---|---|---|---|---|
| 1 | 0, 2, 0, 3 | `1 2 3 4` → t=1 | `8 12` → r=2 | `11 10 9` → b=1 | `5` → l=1 |
| 2 | 1, 1, 1, 2 | `6 7` → t=2 | *(empty: 2 > 1)* → r=1 | skipped (`t=2 > b=1`) | *(empty)* → l=2 |

Now `left = 2 > right = 1`, so the loop stops.

Output: **`1 2 3 4 8 12 11 10 9 5 6 7`**

## Complexity
- **Time:** O(n · m). Each cell is visited exactly once.
- **Space:** O(1) extra, not counting the output vector.

## Bug fix (history)
The original version used **exclusive** bounds for two of the sides:
```cpp
for(int i = top; i < bottom; i++)   // go down: skipped mat[bottom][right]
for(int i = bottom; i > top; i--)   // go up:   skipped mat[top][left]
```
Going left starts at the already-decremented `right`, so the bottom-right corner of each layer was never visited. For example, a 3×3 matrix produced `1 2 3 6 8 7 5` instead of `1 2 3 6 9 8 7 4 5`. Both loops are now inclusive (`<= bottom`, `>= top`). The fixed version was tested on 3×3, 3×4, 4×2, 1×3, 3×1 and 1×1 matrices.
