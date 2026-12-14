# Sliding Window Maximum

## Problem

Given an array `arr` and a window size `k`, find the **maximum element in every contiguous window of size `k`** as it slides from left to right.

Examples:

```text
arr = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
→ [3, 3, 5, 5, 6, 7]

arr = [8, 5, 10, 7, 9, 4, 15, 12, 90, 13], k = 4
→ [10, 10, 10, 15, 15, 90, 90]
```

---

## Intuition

Brute force scans all `k` elements of every window → `O(n*k)`.

To do better, notice: once an element is smaller than some later element **within the same window range**, it can *never* become the window's maximum again — the later, larger element will always be there to beat it, and it will always be true for every window that follows too (until the larger one itself slides out). So smaller elements to the left of a bigger one are permanently useless and can be discarded.

This is the classic **monotonic deque** trick:

- Maintain a deque of **indices**, with values in **decreasing order** front to back.
- The **front** of the deque is always the max of the current window.
- The **back** of the deque gets popped whenever a smaller/equal element shows up (they're now useless).
- The **front** gets popped when it slides outside the current window.

---

## Approach

1. **First window (`i = 0` to `k-1`):**
   - Before pushing index `i`, pop from the back all indices whose value `<= arr[i]` (they can never be a future max while `i`'s value is still around).
   - Push `i` onto the back.
2. Record `arr[dq.front()]` as the answer for the first window.
3. **Remaining windows (`i = k` to `n-1`):**
   - Pop from the **front** if `dq.front()` has slid out of the window, i.e. `dq.front() <= i - k`.
   - Pop from the **back** all indices with value `<= arr[i]`.
   - Push `i` onto the back.
   - Record `arr[dq.front()]` as the answer for this window.
4. Return the collected answers.

Storing **indices** (not values) in the deque is what makes the "outside window" check (`dq.front() <= i - k`) possible.

---

## Code

```cpp
class Solution {
  public:
    vector<int> maxOfSubarrays(vector<int>& arr, int k) {
        // use a deque for storing the window elements
        deque<int> dq;
        vector<int> ans;

        // process the first window
        for(int i = 0; i < k; i++) {
            // remove elements on the back that are smaller than curr element
            while(!dq.empty() && arr[dq.back()] <= arr[i])
                dq.pop_back();

            // push curr element (index) into the dq
            dq.push_back(i);
        }

        // add answer for the first window
        ans.push_back(arr[dq.front()]);

        // process rest of the windows
        for(int i = k; i < arr.size(); i++) {
            // remove elements that are outside current window scope
            while(!dq.empty() && dq.front() <= i - k)
                dq.pop_front();

            // remove elements on the back that are smaller than curr element
            while(!dq.empty() && arr[dq.back()] <= arr[i])
                dq.pop_back();

            // push curr element (index) into the dq
            dq.push_back(i);

            ans.push_back(arr[dq.front()]);
        }

        return ans;
    }
};
```

---

## Example

Consider `arr = [1, 3, -1, -3, 5], k = 3`:

```text
i=0: dq=[0]                         (value 1)
i=1: arr[0]=1 <= arr[1]=3 → pop 0
     dq=[1]                         (value 3)
i=2: arr[1]=3 > arr[2]=-1 → keep
     dq=[1,2]                       (values 3,-1)
→ first window max = arr[1] = 3

i=3: front=1, 1 <= 3-3=0? no → keep
     arr[2]=-1 <= arr[3]=-3? no → keep
     dq=[1,2,3]                     (values 3,-1,-3)
→ ans += arr[1] = 3

i=4: front=1, 1 <= 4-3=1? yes → pop 1
     dq=[2,3]
     arr[3]=-3 <= arr[4]=5 → pop 3
     arr[2]=-1 <= arr[4]=5 → pop 2
     dq=[4]                         (value 5)
→ ans += arr[4] = 5
```

Answer → **[3, 3, 5]**.

---

## Complexity

- **Time:** `O(n)` — each index is pushed and popped from the deque at most once.
- **Space:** `O(k)` — the deque holds at most `k` indices at a time.

---

## Pattern to Remember

```text
new element arr[i]
  ├─ front of dq out of window (dq.front() <= i-k) → pop_front
  ├─ back of dq has smaller/equal value → pop_back (repeat)
  └─ push_back(i)

dq.front() → max of current window (always)
```

### Key Idea

> **A monotonic decreasing deque of indices keeps only "candidates that could still be a future max" → each window's max is always the front, in amortized O(1) per step.**
