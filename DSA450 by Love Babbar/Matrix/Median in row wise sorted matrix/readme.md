# Median in Row-Wise Sorted Matrix

## Problem

Given an `n x m` matrix where **each row is sorted** (but the matrix as a whole isn't), find the **median** of all `n*m` elements. Assumes `n*m` is odd.

Examples:

```text
mat = [[1,3,5],
       [2,6,9],
       [3,6,9]]  → 5
```

---

## Intuition

Extracting and sorting all `n*m` elements would take `O(n*m log(n*m))`. A faster approach: **binary search on the answer value itself**, not on any array index. The key property that makes this valid is that "how many elements in the matrix are `<= x`" is a **monotonically non-decreasing** function of `x` — as `x` increases, the count can only stay the same or grow. That's exactly the property binary search needs; it doesn't require the underlying matrix data to be laid out in any particular searchable order, just this monotonic counting function.

The median is the smallest value `x` such that **more than half** the elements are `<= x`.

---

## Approach

**`median(mat)`:**

1. Find the search range `[low, high]`: `low` = the smallest possible value overall (the smallest of all row-starts, since each row is sorted ascending), `high` = the largest possible value overall (the largest of all row-ends).
2. **Binary search** on this value range: for each candidate `mid`, compute `cnt` = how many matrix elements are `<= mid` (via `countLessThanEq`).
   - If `cnt <= n*m/2`: not enough elements are `<= mid` yet for it to be the median — the true median must be larger, so `low = mid + 1`.
   - Otherwise: `mid` already has enough elements `<= ` it — it's a candidate answer, but a smaller value might still work, so `high = mid - 1`.
3. When the loop ends, `low` has converged to the smallest value where the count condition first holds — that's the median.

**`countLessThanEq(mat, x)`:** since each row is individually sorted, `upper_bound(row, x)` (binary search within that row) gives the count of elements `<= x` in that row in `O(log m)`. Summing across all `n` rows gives the total count in `O(n log m)`, much faster than a full `O(n*m)` scan.

---

## Code

```cpp
class Solution {
  public:
    // Binary search on the ANSWER VALUE (not on array indices): the matrix's actual values are
    // never fully sorted end-to-end, but "how many elements are <= x" is a monotonically
    // non-decreasing function of x — which is exactly the property binary search needs, regardless
    // of whether the underlying data itself is laid out in a searchable order.
    int median(vector<vector<int>> &mat) {
        //fidn min and max elements from the row wie sorted matrix
        int n = mat.size();
        int m = mat[0].size();
        int low = INT_MAX, high = INT_MIN;
        for(int i=0; i <n; i++) {
          low = min(low, mat[i][0]);  //smallest possible value overall: smallest row-start
          high = max(high, mat[i][m-1]);  //largest possible value overall: largest row-end
        }

        //apply binary search, and find first occurence where count of elements less than or equal to mid is greater to n*m/2
        // this finds the smallest value x such that at least (n*m/2 + 1) elements are <= x, which
        // is exactly the median position when n*m is odd (the standard assumption for this problem)
        while(low <= high) {
          int mid = low + (high - low)/2;

          int cnt = countLessThanEq(mat, mid);

          if(cnt <= (n*m)/2) {
            low = mid + 1;  //not enough elements <= mid yet; the median must be larger
          } else {
            high = mid - 1;  //mid already has enough elements <= it; try a smaller candidate
          }
        }

        return low;
    }

    // each row is individually sorted, so binary search (upper_bound) within a row is valid —
    // summing "count of elements <= x" across every row gives the total count in O(n log m)
    // instead of an O(n*m) full scan
    int countLessThanEq(vector<vector<int>> &mat, int x) {
      int cnt = 0;
      for(auto row : mat) {
        cnt += upper_bound(row.begin(), row.end(), x) - row.begin(); //upper bound return the first element which is greater than x, so the index of that element will be the count of elements less than or equal to x
      }
      return cnt;
    }
};
```

---

## Example

Consider `mat = [[1,3,5],[2,6,9],[3,6,9]]` (`n=3,m=3`, all 9 elements sorted: `1,2,3,3,5,6,6,9,9`; true median = `5`, the 5th value):

```text
low = min(1,2,3) = 1, high = max(5,9,9) = 9

low=1,high=9: mid=5, cnt=countLessThanEq(mat,5)
  row[1,3,5]: <=5 -> 3;  row[2,6,9]: <=5 -> 1;  row[3,6,9]: <=5 -> 1   cnt=5
  cnt(5) <= 9/2=4? no -> high=4

low=1,high=4: mid=2, cnt=countLessThanEq(mat,2)
  row1: <=2 -> 1;  row2: <=2 -> 1;  row3: <=2 -> 0   cnt=2
  cnt(2) <= 4? yes -> low=3

low=3,high=4: mid=3, cnt=countLessThanEq(mat,3)
  row1: <=3 -> 2;  row2: <=3 -> 1;  row3: <=3 -> 1   cnt=4
  cnt(4) <= 4? yes -> low=4

low=4,high=4: mid=4, cnt=countLessThanEq(mat,4)
  row1: <=4 -> 2;  row2: <=4 -> 1;  row3: <=4 -> 1   cnt=4
  cnt(4) <= 4? yes -> low=5

low=5,high=4: loop ends (low > high)
```

`median` returns **5** — matching the true median of the 9 sorted values.

---

## Complexity

- **Time:** `O(n log m log(maxVal - minVal))` — binary search over the value range does `O(log(range))` iterations, each calling `countLessThanEq` which costs `O(n log m)`.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
low = min row-start, high = max row-end
binary search on VALUE:
  mid = (low+high)/2
  cnt = count of elements <= mid (sum of upper_bound per row)
  cnt <= n*m/2: low = mid+1   (need a bigger candidate)
  else:         high = mid-1  (mid works, try smaller)
return low
```

### Key Idea

> **Binary search doesn't need the raw data to be sorted end-to-end — it only needs some monotonic function of the candidate answer to check against. Here, "count of elements <= x" is monotonic in x even though the matrix itself isn't globally sorted, which is what makes searching over *values* (not indices) work.**
