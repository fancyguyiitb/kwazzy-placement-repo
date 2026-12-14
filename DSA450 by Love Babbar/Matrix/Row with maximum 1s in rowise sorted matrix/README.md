# Row with Maximum 1s

Given an `n × m` binary matrix where **each row is sorted** (all `0`s come before all `1`s), return the index of the row with the most `1`s. If several rows tie, return the **first** one. If the matrix has no `1` at all, return **`-1`**.

The solution binary searches each row for its first `1`.

## Class: `Solution`

| Member | Description |
|---|---|
| `int rowWithMax1s(vector<vector<int>>& arr)` | For every row, finds the first `1` with `upper_bound`, counts the `1`s as `m − firstOneIndex`, and keeps the row with the largest count. |

## Approach

In a sorted binary row the `1`s form a **suffix**:
```
[0, 0, 1, 1, 1]
       ^ first 1 at index 2  →  ones = 5 - 2 = 3
```
`upper_bound(row.begin(), row.end(), 0)` returns the first element **strictly greater than `0`**, which is the first `1`, in O(log m). If the row is all `0`s, it returns `end()`, giving `firstOneIndex = m` and `ones = 0`.

Tracking the best row:
- `maxOnes` starts at `0` and `ans` at `-1`, so a row needs at least one `1` to be picked. If no row has any, the function returns `-1`.
- The comparison is **strictly** `ones > maxOnes`, so on a tie the earlier row stays as the answer.

## Dry run

```
arr = [[0, 1, 1, 1],
       [0, 0, 1, 1],
       [1, 1, 1, 1],
       [0, 0, 0, 0]]      n = 4, m = 4
```

| row | firstOneIndex | ones | maxOnes / ans after |
|---|---|---|---|
| 0 | 1 | 3 | 3 / **0** |
| 1 | 2 | 2 | 3 / 0 *(2 is not > 3)* |
| 2 | 0 | 4 | 4 / **2** |
| 3 | 4 *(end)* | 0 | 4 / 2 |

Returns **2**.

## Complexity
- **Time:** O(n log m)
- **Space:** O(1)

## Faster alternative: staircase walk, O(n + m)
Start at the **top-right** cell and walk toward the bottom-left:
- if the cell is `1`: this row has at least as many `1`s as the best so far, plus one more. Record `ans = row` and move **left**.
- if the cell is `0`: this row can't beat the best, so move **down**.

```cpp
int row = 0, col = m - 1, ans = -1;
while(row < n && col >= 0) {
    if(arr[row][col] == 1) { ans = row; col--; }
    else row++;
}
return ans;
```
The column pointer only moves left and the row pointer only moves down, so the walk takes at most `n + m` steps. It also returns the first row on ties, since a later row has to reach a column further left to replace the answer. This is the same staircase walk used in [Kth largest in row and col sorted matrix](../Kth%20largest%20in%20row%20and%20col%20sorted%20matrix/README.md).

| Approach | Time |
|---|---|
| Count every row linearly | O(n · m) |
| Binary search each row (this file) | O(n log m) |
| Staircase walk | O(n + m) |

## Tests
Compiled with `-Wall` and checked:
- the example above → `2`
- all zeros → `-1`
- a tie between rows `0` and `1` → `0` (first row wins)
- a last row that is all `1`s → correct row index
