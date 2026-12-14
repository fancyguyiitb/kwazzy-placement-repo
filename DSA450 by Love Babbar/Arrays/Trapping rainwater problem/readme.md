# Trapping Rain Water

## Problem

Given an array `arr` representing an elevation map (bar heights), compute how much water it can **trap** after raining.

Examples:

```text
arr = [4, 2, 0, 3, 2, 5] → 9
arr = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1] → 6
```

---

## Intuition

The water level trapped above any index `i` is bounded by `min(maxToTheLeft(i), maxToTheRight(i)) - arr[i]` — water can't rise higher than the shorter of the two "walls" containing it. Rather than precomputing full left-max and right-max arrays (`O(n)` extra space), a **two-pointer** approach closes in from both ends while tracking `leftMax` and `rightMax` as it goes: whichever side currently has the **smaller** running max is the side whose trapped-water amount is already fully determined, because the *other* side's eventual maximum (once fully explored) can only be `>= ` what's already been seen — so it can never become the limiting (smaller) wall for the side being resolved.

---

## Approach

1. `left = 0`, `right = n-1`, `leftMax = 0`, `rightMax = 0`, `ans = 0`.
2. While `left < right`:
   - Update `leftMax = max(leftMax, arr[left])` and `rightMax = max(rightMax, arr[right])`.
   - **If `leftMax < rightMax`**: the left side's wall is currently the shorter one, so it's safe to resolve `arr[left]`'s trapped water now: `ans += leftMax - arr[left]` (water trapped above `arr[left]`, capped by `leftMax` since that's the boundary — `rightMax` is guaranteed to be at least as tall). Advance `left++`.
   - **Otherwise**: symmetric — resolve `arr[right]`'s trapped water using `rightMax`, and move `right--`.
3. Return `ans`.

---

## Code

```cpp
class Solution {
  public:
    int maxWater(vector<int> &arr) {
        int ans = 0;
        int n = arr.size();
        int leftMax = 0, rightMax = 0;
        int left = 0, right = n - 1;

        // Two pointers closing inward: at any point, whichever side has the smaller `max-so-far`
        // is the one whose water level is already fully determined — the taller side's eventual
        // max can only help (never hurt) that shorter side's boundary, so it's always safe to
        // resolve the smaller-max side immediately, without waiting to see the rest of the array.
        while(left < right) {
            //update leftMax and rightMax
            leftMax = max(leftMax, arr[left]);
            rightMax = max(rightMax, arr[right]);

            //if left boundary is smaller, we can trap water at left index
            if(leftMax < rightMax) {
                ans += leftMax - arr[left]; //water trapped above arr[left] is bounded by leftMax
                left++;
            }
            else {
                ans += rightMax - arr[right]; //water trapped above arr[right] is bounded by rightMax
                right--;
            }
        }

        return ans;
    }
};
```

---

## Example

Consider `arr = [4, 2, 0, 3, 2, 5]` (expected answer: `9`):

```text
left=0,right=5, leftMax=0,rightMax=0, ans=0

leftMax=max(0,4)=4, rightMax=max(0,5)=5 -> leftMax<rightMax -> ans+=4-4=0 -> ans=0; left=1
leftMax=max(4,2)=4, rightMax=max(5,5)=5 -> leftMax<rightMax -> ans+=4-2=2 -> ans=2; left=2
leftMax=max(4,0)=4, rightMax=max(5,5)=5 -> leftMax<rightMax -> ans+=4-0=4 -> ans=6; left=3
leftMax=max(4,3)=4, rightMax=max(5,5)=5 -> leftMax<rightMax -> ans+=4-3=1 -> ans=7; left=4
leftMax=max(4,2)=4, rightMax=max(5,5)=5 -> leftMax<rightMax -> ans+=4-2=2 -> ans=9; left=5

left(5) < right(5)? false -> loop ends
```

`maxWater` returns **9**.

---

## Complexity

- **Time:** `O(n)` — `left` and `right` together traverse the array once, each step advancing exactly one pointer.
- **Space:** `O(1)` extra — no left-max/right-max arrays needed, just a few running scalars.

---

## Pattern to Remember

```text
left=0, right=n-1, leftMax=rightMax=0, ans=0
while left < right:
  leftMax = max(leftMax, arr[left]); rightMax = max(rightMax, arr[right])
  if leftMax < rightMax: ans += leftMax - arr[left]; left++
  else:                  ans += rightMax - arr[right]; right--
```

### Key Idea

> **Water trapped at a point is capped by the shorter of its two walls — and whichever running max (left or right) is currently smaller is guaranteed to remain the limiting wall for its side, since the other side's max can only grow larger from here, never smaller. That guarantee is what lets the two-pointer approach resolve one side at a time without ever needing to look ahead.**
