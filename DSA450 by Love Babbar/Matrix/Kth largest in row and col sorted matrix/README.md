# Kth Smallest Element in a Row- and Column-Sorted Matrix

Given an `n × n` matrix where every row and every column is sorted in ascending order, find the `k`-th smallest element. The solution runs a binary search over the **range of values** and uses a linear "staircase" walk to count how many elements are `<= mid`. It does not flatten the matrix or use a heap.

> The folder is named "Kth largest", but the method solves **k-th smallest** (the GFG problem statement). To get the k-th *largest*, call `kthSmallest(mat, n*n - k + 1)`.

## Class: `Solution`

| Member | Description |
|---|---|
| `int kthSmallest(vector<vector<int>> &mat, int k)` | Entry point. Binary searches the value range `[mat[0][0], mat[n-1][n-1]]` for the smallest value with at least `k` elements `<=` it. |
| `int countLessThanOrEqual(vector<vector<int>> &mat, int target)` | Counts elements `<= target` in O(n + m) by walking from the bottom-left corner. |

## Approach

### 1. Binary search on values, not indices
The matrix is not sorted as one flat list, so you can't binary search over positions. The values themselves are bounded, though:
- the smallest element is `mat[0][0]` (top-left)
- the largest element is `mat[n-1][n-1]` (bottom-right)

For any candidate value `mid`, let `cnt = number of elements <= mid`. As `mid` grows, `cnt` never decreases, so it can be binary searched:
```
cnt < k   →  answer is bigger than mid       →  low  = mid + 1
cnt >= k  →  mid could be the answer          →  high = mid - 1
```
When the loop ends, `low` is the **smallest value with `cnt >= k`**. That value is always an actual element of the matrix. If it weren't, `low - 1` would have the same count, so `low` wouldn't be the smallest such value.

### 2. Counting with a staircase walk
Start at the **bottom-left** cell `(n-1, 0)`:
- If `mat[row][col] <= target`: the column is sorted, so every cell above it (`row + 1` cells in total) is also `<= target`. Add `row + 1` and move **right**.
- Otherwise: this cell and everything below it in this column are too big. Move **up**.

Each step either moves right or moves up, so the walk takes at most `n + m` steps.

## Dry run

```
mat = [[16, 28, 60, 64],
       [22, 41, 63, 91],
       [27, 50, 87, 93],
       [36, 78, 87, 94]],   k = 3
```
Sorted order: `16, 22, 27, 28, 36, ...`, so the expected answer is **27**.

| low | high | mid | count(<= mid) | decision |
|---|---|---|---|---|
| 16 | 94 | 55 | 7 (`16,22,27,36,28,41,50`) | `7 >= 3` → `high = 54` |
| 16 | 54 | 35 | 4 (`16,22,27,28`) | `4 >= 3` → `high = 34` |
| 16 | 34 | 25 | 2 (`16,22`) | `2 < 3` → `low = 26` |
| 26 | 34 | 30 | 4 (`16,22,27,28`) | `4 >= 3` → `high = 29` |
| 26 | 29 | 27 | 3 (`16,22,27`) | `3 >= 3` → `high = 26` |
| 26 | 26 | 26 | 2 (`16,22`) | `2 < 3` → `low = 27` |

`low = 27 > high = 26`, so the loop stops and the function returns **27**.

Staircase walk for `target = 27`:
```
(3,0)=36 > 27  → up
(2,0)=27 <= 27 → ans += 3 (27, 22, 16), right
(2,1)=50 > 27  → up
(1,1)=41 > 27  → up
(0,1)=28 > 27  → up → row = -1, stop        count = 3
```

## Complexity
- **Time:** O(n · log(max − min)). Each of the `log(max − min)` binary search steps runs an O(n) count.
- **Space:** O(1)

Other approaches:
| Approach | Time | Space |
|---|---|---|
| Flatten + sort | O(n² log n) | O(n²) |
| Min-heap (push first column, pop k times) | O(k log n) | O(n) |
| **Binary search on values (this)** | **O(n log(max − min))** | **O(1)** |

## Notes
- `high = mat[n-1][n-1]` assumes a **square** matrix. For `n × m`, use `mat[n-1][m-1]`. `countLessThanOrEqual` already handles `n × m`.
- `high - low` can overflow `int` if the values span almost the whole int range (for example `-2e9` to `2e9`). Use `long long` for `low`, `high` and `mid` in that case.
- `col < mat[0].size()` compares `int` with `size_t`. It works, but gives a sign-compare warning with `-Wall`.
