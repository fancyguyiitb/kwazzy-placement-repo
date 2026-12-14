# Count Triplets With Sum Smaller Than K

## Problem

Given an array `arr` and a target `sum`, count the number of triplets `(i, j, k)` (distinct indices) such that `arr[i] + arr[j] + arr[k] < sum`.

Examples:

```text
arr = [5, 1, 3, 4, 7], sum = 12 → 4   ((1,3,4), (1,3,5), (1,3,7), (1,4,5), all < 12)
```

---

## Intuition

This uses the same **sort + two-pointer** skeleton as 3Sum, but instead of searching for an *exact* match, it counts everything *under* a threshold — which allows counting many triplets at once instead of one at a time.

The key trick: for a fixed `i` and `j`, if `arr[i] + arr[j] + arr[k] < sum` for the current `k`, then because the array is sorted **ascending**, every index `k'` with `j < k' <= k` satisfies `arr[k'] <= arr[k]`, so `arr[i] + arr[j] + arr[k'] <= arr[i] + arr[j] + arr[k] < sum` too. That means **all `(k - j)` triplets** formed by pairing this `j` with every index from `j+1` to `k` are valid — counted in one step, without checking each individually.

---

## Approach

1. **Sort `arr`** — this is what makes the "all indices up to `k` also work" shortcut valid.
2. Loop `i` from `0` to `n-3` (need at least 2 more elements after it).
3. Two pointers `j = i+1`, `k = n-1`:
   - If `arr[i] + arr[j] + arr[k] < sum`: **every** `k'` in `(j, k]` paired with this `j` also gives a sum `< target` — add `k - j` to the count in one step, then advance `j++` (move to the next `j` candidate).
   - Otherwise (sum too big): shrink from the right, `k--`, to try a smaller third element.
4. Return `cnt`.

---

## Code

```cpp
class Solution {
  public:
    // Sort + two pointers, same skeleton as 3Sum but counting triplets under a threshold instead of
    // finding an exact match. The key trick: once arr[i]+arr[j]+arr[k] < sum for the CURRENT j and
    // k, every k' with j < k' <= k also satisfies arr[i]+arr[j]+arr[k'] < sum (since the array is
    // sorted ascending, arr[k'] <= arr[k]) — so all (k-j) triplets from that fixed j, paired with
    // every index between j+1 and k, count at once without needing to check each individually.
    int countTriplets(int sum, vector<int>& arr) {
        int n = arr.size();
        int cnt = 0;
        
        sort(arr.begin(), arr.end());
        
        for(int i=0; i<n-2; i++) {
                
            int j = i + 1, k = n-1;
            
            while(j < k) {
                int temp = arr[i] + arr[j] + arr[k];
                
                if(temp < sum) {
                    cnt += k - j; // every k' in (j, k] pairs with this j to also give a sum < target
                    ++j;
                }
                else
                    --k; // sum too big; shrink from the right to reduce it
            }
        }
        
        return cnt;
    }
};
```

---

## Example

Consider `arr = [5, 1, 3, 4, 7]`, `sum = 12` (sorted: `[1,3,4,5,7]`, expected answer `4`):

```text
i=0 (1): j=1, k=4
  temp=1+3+7=11 < 12 -> cnt += 4-1=3 (cnt=3); j=2
  temp=1+4+7=12 < 12? no -> k=3
  temp=1+4+5=10 < 12 -> cnt += 3-2=1 (cnt=4); j=3
  j(3) < k(3)? no -> loop ends

i=1 (3): j=2, k=4
  temp=3+4+7=14 < 12? no -> k=3
  temp=3+4+5=12 < 12? no -> k=2
  j(2) < k(2)? no -> loop ends

i=2 (4): j=3, k=4
  temp=4+5+7=16 < 12? no -> k=3
  j(3) < k(3)? no -> loop ends

i=3: i < n-2=3? no -> loop ends
```

`countTriplets` returns **4**.

---

## Complexity

- **Time:** `O(n^2)` — `O(n)` outer loop over `i`, each with an `O(n)` two-pointer sweep; sorting is `O(n log n)`, dominated by the `O(n^2)` search.
- **Space:** `O(1)` extra (excluding the sort's internal space).

---

## Pattern to Remember

```text
sort arr
for i in [0, n-2):
  j, k = i+1, n-1
  while j < k:
    sum = arr[i]+arr[j]+arr[k]
    sum < target: cnt += (k-j); j++    // batch-count everyone from j+1 to k
    sum >= target: k--
```

### Key Idea

> **When counting "how many satisfy a threshold" instead of finding an exact match, a sorted two-pointer sweep can often count a whole RANGE of valid combinations in one step instead of checking each one — the moment one boundary case is confirmed valid, sortedness guarantees everything on the "easier" side of it is valid too.**
