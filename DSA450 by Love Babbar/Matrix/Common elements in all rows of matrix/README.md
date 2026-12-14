# Common Elements in All Rows of a Matrix

Given an `n × m` matrix, return every distinct element that appears in **all** `n` rows, in sorted order. The rows are **not** assumed to be sorted. The solution uses one hash map and a single pass over the matrix.

## Class: `Solution`

| Member | Description |
|---|---|
| `vector<int> commonElements(vector<vector<int>> &mat, int n, int m)` | Scans the matrix row by row and tracks how many consecutive rows (starting from row 0) each value has appeared in. It returns the values that reached `n`, sorted. |

## Approach

`mp[x]` stores **how many rows so far (starting from row 0, with no gaps) contain `x`**.

- **Row 0:** insert every distinct value with count `1`. The `mp.find(...) == mp.end()` check makes sure a value repeated in row 0 is only counted once.
- **Row `i` (i ≥ 1):** for each value `x`, increment only if `mp[x] == i`, meaning `x` appeared in every row `0 … i-1`.
  - If `x` was missing from some earlier row, `mp[x] < i` and it can never catch up.
  - If `x` appears twice in row `i`, the first occurrence raises `mp[x]` to `i + 1`. The second occurrence sees `i + 1 != i` and is skipped, so duplicates don't inflate the count.
- **At the end:** a value is common to all rows exactly when `mp[x] == n`. Collect those values and sort them.

Because of the `== i` check, you don't need a separate "seen in this row" set.

## Dry run

```
mat = [[1, 2, 1, 4, 8],
       [3, 7, 8, 5, 1],
       [8, 7, 7, 3, 1],
       [8, 1, 2, 7, 9]]      n = 4, m = 5
```

| After row | map state (relevant entries) | notes |
|---|---|---|
| 0 | `1→1, 2→1, 4→1, 8→1` | the second `1` is skipped by the `find` check |
| 1 | `1→2, 8→2`, `2→1, 4→1`, `3→0, 7→0, 5→0` | `3, 7, 5` get inserted as `0` by `mp[]` but aren't incremented (`0 != 1`) |
| 2 | `1→3, 8→3`, `7→0, 3→0` | the second `7` in row 2 changes nothing either way |
| 3 | `1→4, 8→4`, `2→1, 7→0, 9→0` | `2` has `mp = 1 != 3`, so it stays at `1` |

Values with count `== 4`: `{1, 8}`. After sorting, the function returns **`[1, 8]`**.

## Complexity
- **Time:** O(n · m) for the scan, plus O(k log k) to sort the `k` answers
- **Space:** O(m) for distinct values from row 0. In the worst case it's O(n · m), because `mp[]` inserts every unseen value as `0` (see notes).

## Notes
- **`operator[]` inserts keys.** In the `else` branch, `mp[mat[i][j]]` creates a `0` entry for every value not already in the map. The result is still correct (`0` never equals `i ≥ 1` or `n ≥ 1`), but the map can grow to O(n·m). Using `auto it = mp.find(x); if(it != mp.end() && it->second == i) it->second++;` keeps it at O(m).
- **Early exit:** if no value reached count `i + 1` after row `i`, the answer is already empty and the remaining rows could be skipped.
- **If the rows were sorted,** you could use O(1) extra space instead: keep one pointer per row starting at the end, and repeatedly move every pointer to the current minimum of the row ends.
