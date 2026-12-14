# Smallest Subarray With Sum Greater Than Given Value

## Problem

Given an array `arr` of non-negative integers and an integer `x`, find the length of the **smallest contiguous subarray** whose sum is **strictly greater than** `x`. Return `0` if no such subarray exists.

Examples:

```text
arr = [1, 4, 45, 6, 0, 19], x = 51 → 3   ([4, 45, 6], sum = 55)
arr = [1, 10, 5, 2, 7],     x = 9  → 1   ([10])
```

---

## Intuition

Because every element is **non-negative**, growing a window (extending its right edge) can only ever increase or keep the same its sum, and shrinking it (moving the left edge forward) can only ever decrease or keep the same its sum. This monotonicity is exactly what makes a **sliding window** work here: expand the window until its sum exceeds `x`, then greedily shrink it from the left for as long as it's still over `x` — recording the window size at each valid point — since a smaller window with a still-qualifying sum is always at least as good as a larger one.

---

## Approach

1. `left = 0`, `sum = 0`, `minLength = INT_MAX` (no valid subarray found yet).
2. For each `right` from `0` to `n-1`:
   - Add `arr[right]` to `sum` (extend the window).
   - While `sum > x` (the window is currently a valid candidate):
     - Record `minLength = min(minLength, right - left + 1)` — the current window size.
     - Shrink from the left: subtract `arr[left]` from `sum` and advance `left`, trying to find an even smaller valid window ending at (or before) `right`.
3. Return `minLength`, or `0` if it's still `INT_MAX` (no window's sum ever exceeded `x`).

---

## Code

```cpp
class Solution {
  public:
    // Sliding window: relies on array elements being non-negative, which guarantees that growing
    // the window (right++) never decreases `sum` and shrinking it (left++) never increases it —
    // that monotonicity is what makes "shrink from the left as long as we're still over x" valid
    // without ever needing to re-examine a wider window once a narrower one has already worked.
    int smallestSubWithSum(int x, vector<int>& arr) {
        int left = 0, sum = 0, minLength = INT_MAX;

        for(int right = 0; right < arr.size(); right++) {
            sum += arr[right];

            // shrink from the left while the window sum stays > x, recording the window size at
            // each valid (still > x) point before removing the leftmost element and trying to shrink
            // further — this greedily finds the smallest valid window ending at (or before) `right`
            while(sum > x) {
                minLength = min(minLength, right - left + 1);
                sum -= arr[left];
                left++;
            }
        }
        return minLength == INT_MAX ? 0 : minLength; //0 if no subarray's sum ever exceeded x
    }
};
```

---

## Example

Consider `arr = [1, 4, 45, 6, 0, 19]`, `x = 51`:

```text
left=0, sum=0, minLength=INF

right=0: sum=1              -> 1>51? no
right=1: sum=5              -> 5>51? no
right=2: sum=50             -> 50>51? no
right=3: sum=56             -> 56>51? yes
           minLength=min(INF, 3-0+1=4)=4; sum-=arr[0]=1 -> 55; left=1
           55>51? yes
           minLength=min(4, 3-1+1=3)=3; sum-=arr[1]=4 -> 51; left=2
           51>51? no (not strictly greater) -> stop shrinking
right=4: sum=51              -> 51>51? no
right=5: sum=70              -> 70>51? yes
           minLength=min(3, 5-2+1=4)=3 (unchanged); sum-=arr[2]=45 -> 25; left=3
           25>51? no -> stop shrinking
```

`smallestSubWithSum` returns **3** — the subarray `[4, 45, 6]` (sum `55`).

---

## Complexity

- **Time:** `O(n)` — `left` only ever moves forward, so across the whole run it advances at most `n` times total, in addition to `right`'s `n` steps.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
left=0, sum=0, minLength=INF
for right in [0, n):
  sum += arr[right]
  while sum > x:
    minLength = min(minLength, right-left+1)
    sum -= arr[left]; left++
return minLength (or 0 if never found)
```

### Key Idea

> **Non-negative elements make subarray sums monotonic in window size, which is exactly the property a sliding window exploits — grow until the condition holds, then greedily shrink while it still holds, since neither pointer ever needs to backtrack once monotonicity guarantees the greedy shrink is always safe.**
