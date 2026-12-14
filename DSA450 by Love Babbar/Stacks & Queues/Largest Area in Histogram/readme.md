# Largest Rectangular Area in a Histogram

## Problem

Given an array `arr` where `arr[i]` is the height of the `i`-th bar (width `1` each), find the **largest rectangular area** that can be formed in the histogram.

Examples:

```text
arr = [60, 20, 50, 40, 10, 50, 60]
→ 100

arr = [2, 1, 5, 6, 2, 3]
→ 10   (bars of height 5 and 6)
```

---

## Intuition

For each bar `i`, find the **widest rectangle** whose height is exactly `arr[i]`.

That rectangle extends:

- Left until a **strictly smaller** bar (Previous Smaller Element).
- Right until a **strictly smaller** bar (Next Smaller Element).

```text
width  = NSE[i] - PSE[i] - 1
area   = height[i] * width
```

Take the maximum area over all bars.

---

## Approach

1. Compute `NSE` (next smaller element index) for every bar using a monotonic stack (right → left).
2. Compute `PSE` (previous smaller element index) using a monotonic stack (left → right).
3. If no NSE exists, treat it as `n` (right boundary past the end).
4. For each `i`:
   - `area = arr[i] * (next[i] - prev[i] - 1)`
   - Track the maximum.

---

## Code

```cpp
class Solution {
  public:
    int getMaxArea(vector<int> &arr) {
        int n = arr.size();
        vector<int> next = nse(arr);
        vector<int> prev = pse(arr);

        int maxArea = INT_MIN;

        for(int i = 0; i < n; i++) {
            int l = arr[i];

            if(next[i] == -1)
                next[i] = n;

            int b = next[i] - prev[i] - 1;
            maxArea = max(maxArea, l * b);
        }

        return maxArea;
    }

    vector<int> nse(vector<int> &arr) {
        int n = arr.size();
        vector<int> ans(n, -1);
        stack<int> st;

        for(int i = n - 1; i >= 0; i--) {
            while(!st.empty() && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                ans[i] = st.top();

            st.push(i);
        }
        return ans;
    }

    vector<int> pse(vector<int> &arr) {
        int n = arr.size();
        vector<int> ans(n, -1);
        stack<int> st;

        for(int i = 0; i < n; i++) {
            while(!st.empty() && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                ans[i] = st.top();

            st.push(i);
        }
        return ans;
    }
};
```

---

## Example

Consider:

```text
arr = [2, 1, 5, 6, 2, 3]
```

For bar index `2` (height `5`):

```text
PSE = 1 (height 1)
NSE = 4 (height 2)
width = 4 - 1 - 1 = 2
area  = 5 * 2 = 10
```

This is the maximum.

---

## Complexity

- **Time:** `O(n)` — NSE + PSE + one scan.
- **Space:** `O(n)` — stacks and index arrays.

---

## Pattern to Remember

```text
For each bar i:
   find PSE index
   find NSE index
        ↓
 width = NSE - PSE - 1
 area  = height * width
        ↓
     take MAX
```

### Key Idea

> **Each bar's best rectangle is bounded by the nearest smaller bars on both sides → NSE + PSE.**
