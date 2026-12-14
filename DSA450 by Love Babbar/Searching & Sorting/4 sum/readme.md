# 4Sum

## Problem

Given an array `arr` and a `target`, find all **unique quadruplets** `[arr[i], arr[j], arr[k], arr[l]]` (distinct indices) whose sum equals `target`.

Examples:

```text
arr = [1, 0, -1, 0, -2, 2], target = 0
→ [[-2,-1,1,2], [-2,0,0,2], [-1,0,0,1]]
```

---

## Intuition

This extends the classic [Three Sum](../../Arrays/Three%20Sum/readme.md) pattern by one more level: fix the two *smallest-index* elements of the quadruplet with nested loops (`i`, `j`), then find the remaining pair with a **two-pointer** sweep (`k` starting just after `j`, `l` at the end) — exactly the Two Sum (sorted-array) technique nested inside. Sorting first is what makes both the two-pointer search *and* the duplicate-skipping checks valid at every nesting level.

---

## Approach

1. **Sort `arr`** — enables the two-pointer search and adjacent-duplicate detection at all 4 levels.
2. Loop `i` from `0` to `n-1`:
   - **Skip duplicate `i`**: if `arr[i] == arr[i-1]`, this value was already fully explored as a previous `i` — skip.
   - Loop `j` from `i+1` to `n-1`:
     - **Skip duplicate `j`**: if `arr[j] == arr[j-1]` (and `j` isn't immediately after `i`, which would make it a legitimately new pairing) — skip.
     - Set `k = j+1`, `l = n-1`.
     - While `k < l`:
       - `sum = arr[i] + arr[j] + arr[k] + arr[l]` (cast to `long long` before summing — 4 values near `INT_MAX`/`INT_MIN` could overflow a plain `int` sum before it's even compared against `target`).
       - **`sum == target`**: found a quadruplet — push it. Skip forward past any run of duplicate values at `k`, and skip backward past any run of duplicate values at `l` (mirroring the direction each pointer moves in, same as in 3Sum). Then advance `k++`, `l--` once more to move past the quadruplet just used.
       - **`sum < target`**: too small — advance `k++`.
       - **`sum > target`**: too big — decrement `l--`.
3. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    // Same nested-two-pointer pattern as 3Sum, extended one level: fix the two smallest elements
    // (i, j) with nested loops, then use two pointers (k, l) for the remaining two — sorting first
    // is what makes both the two-pointer search AND the adjacent-duplicate-skip checks valid at
    // every level (i, j, k, l).
    vector<vector<int>> fourSum(vector<int> &arr, int target) {
        vector<vector<int>> ans;
        int n = arr.size();
        sort(arr.begin(), arr.end());

        for(int i=0; i < n; i++) {
            //avoid duplicates for i
            if(i > 0 && arr[i] == arr[i-1]) 
                continue;

            for(int j=i+1; j < n; j++) {
                //avoid duplicates for j
                if(j != i + 1 && arr[j] == arr[j-1]) 
                    continue;

                int k = j + 1, l = n - 1;

                while(k < l) {
                    // cast to long long before summing: 4 ints near INT_MAX/INT_MIN could overflow
                    // a plain int sum before the comparison against `target` even happens
                    long long sum = (long long)arr[i] + arr[j] + arr[k] + arr[l];

                    if(sum == target) {
                        ans.push_back({arr[i], arr[j], arr[k], arr[l]});
                        k++;
                        l--;

                        //avoid duplicates for k
                        while(k < l && arr[k] == arr[k-1]) 
                            k++;

                        //avoid duplicates for l
                        while(k < l && arr[l] == arr[l+1]) 
                            l--;
                    }

                    else if(sum < target) 
                        k++;

                    else 
                        l--;
                }
            }
        }
        return ans;
    }
};
```

---

## Example

Consider `arr = [1, 0, -1, 0, -2, 2]`, `target = 0` (sorted: `[-2,-1,0,0,1,2]`):

```text
i=0(-2): j=1(-1): k=2,l=5
  sum=-2-1+0+2=-1 <0 -> k++ (k=3)
  sum=-2-1+0+2=-1 <0 -> k++ (k=4)
  sum=-2-1+1+2=0 ==target -> push [-2,-1,1,2]; k=5,l=4 -> k<l false, loop ends

  j=2(0): k=3,l=5
  sum=-2+0+0+2=0 ==target -> push [-2,0,0,2]; k=4,l=4 -> k<l false, loop ends

  j=3: arr[3]==arr[2]==0, j != i+1 -> duplicate, skip

i=1(-1): j=2(0): k=3,l=5
  sum=-1+0+0+2=1 >0 -> l-- (l=4)
  sum=-1+0+0+1=0 ==target -> push [-1,0,0,1]; k=4,l=3 -> k<l false, loop ends

  j=3: duplicate (arr[3]==arr[2]), skip
  j=4(1): k=5,l=5 -> k<l false, no iterations

i=2(0): j=3(0): k=4,l=5
  sum=0+0+1+2=3 >0 -> l-- (l=4) -> k<l false, loop ends

  j=4(1): k=5,l=5 -> k<l false, no iterations

i=3,4,5: not enough room left for j,k,l
```

`fourSum` returns **`[[-2,-1,1,2], [-2,0,0,2], [-1,0,0,1]]`**.

---

## Complexity

- **Time:** `O(n^3)` — `O(n^2)` for the nested `i`, `j` loops, each with an `O(n)` two-pointer sweep; sorting is `O(n log n)`, dominated by the `O(n^3)` search.
- **Space:** `O(1)` extra (excluding the output and the sort's internal space).

---

## Pattern to Remember

```text
sort arr
for i in [0, n): skip if arr[i]==arr[i-1]
  for j in [i+1, n): skip if arr[j]==arr[j-1] (and j != i+1)
    k, l = j+1, n-1
    while k < l:
      sum = arr[i]+arr[j]+arr[k]+arr[l]   (use a wider type to avoid overflow)
      sum == target: record; skip k-duplicates forward, l-duplicates backward; then k++, l--
      sum <  target: k++
      sum >  target: l--
```

### Key Idea

> **k-Sum problems generalize by nesting: fix `k-2` elements with loops (each skipping duplicates the same way), then solve the remaining 2-element subproblem with the sorted two-pointer technique — the same duplicate-skipping and overflow-awareness patterns just repeat at each additional level of nesting.**
