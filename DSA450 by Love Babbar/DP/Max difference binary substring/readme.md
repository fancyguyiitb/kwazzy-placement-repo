# Maximum Difference of Zeros and Ones in Binary String

## Problem

Given a binary string `s`, find the **maximum value of (count of `0`s − count of `1`s)** over all substrings of `s`. If `s` has no `0` at all, return `-1`.

Examples:

```text
s = "1101" → 1    (substring "0" alone: 1 zero - 0 ones = 1)
s = "000"  → 3    (whole string: 3 zeros - 0 ones = 3)
s = "111"  → -1   (no zeros anywhere)
```

---

## Intuition

"Count of `0`s minus count of `1`s" over a substring is just a **sum** if each `'0'` is mapped to `+1` and each `'1'` is mapped to `-1` — the sum of that mapped array over any range equals exactly the original difference for that range. So the problem reduces directly to **maximum subarray sum**, solvable with the classic **Kadane's algorithm**.

---

## Approach

1. **Transform the string into an array**: `arr[i] = +1` if `s[i] == '0'`, else `arr[i] = -1`.
2. **Run Kadane's algorithm** to find the maximum sum of any contiguous subarray of `arr`:
   - Keep a running `sum`. If `sum` ever drops below `0`, reset it to `0` — a negative running sum can only drag down anything appended after it, so it's never beneficial to carry forward; starting fresh from the current element is always at least as good.
   - Add the current element to `sum`, then update the running best `ans = max(ans, sum)`.
3. `ans` only stays at its initial `INT_MIN` if the loop never executed (empty `s`); for any non-empty `s`, it holds the true maximum difference — which can legitimately be negative (e.g. `s = "1"` correctly returns `-1`, since the only substring has 0 zeros and 1 one). Return `-1` only in the empty-string edge case; otherwise return `ans` as-is.

---

## Code

```cpp
class Solution {
  public:
    int maxSubstring(string &s) {
        //convert string to array of 1 and -1, where 0 is 1 and 1 is -1. Then find the maximum sum subarray of this array. If the maximum sum is negative, return -1.
        // "difference between 0-count and 1-count" for a substring is exactly the sum of this array
        // over that substring, so the original problem reduces directly to maximum subarray sum.
        int n = s.size();
        vector<int> arr(n);
        for(int i=0; i < n; i++) {
            if(s[i] == '0')
                arr[i] = 1;
                
            else 
                arr[i] = -1;
        }
        
        //using kadane's algorithm to find the maximum sum subarray
        int sum = 0;
        int ans = INT_MIN;
        for(int i=0; i < n; i++) {
            // a negative running sum can only drag down any subarray extended from it, so it's
            // never beneficial to carry it forward — start fresh from the current element instead
            if(sum < 0)
                sum = 0;
            
            sum += arr[i];
            
            ans = max(ans, sum);
        }
        
        // ans only stays INT_MIN if the loop never ran (empty s); for any non-empty s, ans is set to
        // the real best difference, even if that best difference is itself negative (e.g. s = "1"
        // legitimately returns -1, since the only substring "1" has 0 zeros and 1 one)
        return ans == INT_MIN ? -1 : ans;
    }
};
```

---

## Example

Consider `s = "1101"`:

```text
arr = [-1, -1, +1, -1]

i=0: sum(0) not < 0 → sum += -1 = -1 → ans = max(-INF, -1) = -1
i=1: sum(-1) < 0 → reset sum=0 → sum += -1 = -1 → ans = max(-1, -1) = -1
i=2: sum(-1) < 0 → reset sum=0 → sum += 1 = 1 → ans = max(-1, 1) = 1
i=3: sum(1) not < 0 → sum += -1 = 0 → ans = max(1, 0) = 1
```

`maxSubstring` returns **1** — the substring `"0"` (index `2`) alone has `1` zero and `0` ones, a difference of `1`, which is the best over every substring of `"1101"`.

---

## Complexity

- **Time:** `O(n)` — one pass to build `arr`, one Kadane pass.
- **Space:** `O(n)` for `arr` (could be reduced to `O(1)` by mapping each character on the fly inside the Kadane loop instead of materializing the array first).

---

## Pattern to Remember

```text
map '0' -> +1, '1' -> -1
run Kadane's algorithm (max subarray sum) over the mapped array
  if running sum < 0: reset to 0 (a negative prefix never helps)
  sum += current; ans = max(ans, sum)
answer = ans (or -1 only for an empty input string)
```

### Key Idea

> **"Difference of two counts over a range" is just a sum in disguise — remap each element to `+1`/`-1` for whichever count should be subtracted, and the problem becomes a standard maximum-subarray-sum instance solvable by Kadane's algorithm in linear time.**
