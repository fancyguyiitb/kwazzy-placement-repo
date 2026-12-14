# Maximal Rectangle in Binary Matrix

## Problem

Given a binary matrix `mat` (containing only `0`s and `1`s), find the area of the **largest rectangle** consisting entirely of `1`s.

Examples:

```text
mat = [[1,0,1,0,0],
       [1,0,1,1,1],
       [1,1,1,1,1],
       [1,0,0,1,0]]
→ 6   (rows 1-2, columns 2-4: a 2x3 block of 1s)
```

---

## Intuition

This reduces to the classic **"largest rectangle in a histogram"** problem, applied row by row. For each cell, compute how many consecutive `1`s are stacked directly above it (including itself) — that's exactly the "bar height" of a histogram if you imagine standing on that row and looking upward. Once every row has been converted into a histogram of heights, the largest all-`1`s rectangle **ending at or above** that row is just the largest rectangle in that row's histogram. Taking the max over all rows gives the overall answer.

---

## Approach

**`maxArea(mat)`:**

1. Build a `prefix` matrix where `prefix[row][col]` = the number of consecutive `1`s ending at `(row, col)`, counted upward within the same column: if `mat[row][col] == 0`, reset to `0`; otherwise, it's one more than `prefix[row-1][col]` (tracked via a running `sum` per column as `row` increases).
2. For each row of `prefix` (treated as a histogram of bar heights), compute the largest rectangle in that histogram via `maxRectangleAreaHistogram`, and track the overall maximum.

**`maxRectangleAreaHistogram(heights)`:** the standard **next/previous smaller element** technique:

1. For each bar `i`, its height `heights[i]` could be the limiting height of a rectangle spanning from just after the **previous smaller** bar (`prev[i]`) to just before the **next smaller** bar (`next[i]`) — since every bar in that span is `>= heights[i]`, a rectangle of height `heights[i]` fits across that whole width.
2. Width = `next[i] - prev[i] - 1` (if `next[i]` is `-1`, i.e. no smaller bar found to the right, treat it as `n`, meaning the rectangle extends to the end of the histogram).
3. Area = `heights[i] * width`. Track the max over all `i`.

**`nse(arr)` / `pse(arr)`** (next/previous smaller element, by index): a standard **monotonic stack** scan.

- `pse` scans left to right; `nse` scans right to left.
- The stack holds indices of a strictly-increasing-height run seen so far (from the scan's perspective); before pushing/recording the current index, pop off every stacked index whose height is `>=` the current height (since those can no longer be anyone's "previous/next smaller" once a smaller-or-equal bar has appeared).
- A sentinel `-1` is pushed onto the stack before scanning starts, representing "boundary — no smaller element exists." **Before dereferencing `arr[st.top()]`, the code must check `st.top() != -1`** — the sentinel isn't a real array index, so accessing `arr[-1]` would be undefined behavior (since `operator[]` takes an unsigned index type, `-1` silently becomes an enormous out-of-bounds index rather than a clean array-index error).

---

## Code

```cpp
class Solution {
  public:
    int maxArea(vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        //create a prefix sum array to store the heights of the histogram
        vector<vector<int>> prefix(n, vector<int>(m, 0));
        for(int col = 0; col < m; col++) {
            int sum = 0;
            for(int row = 0; row < n; row++) {
                if(mat[row][col] == 0) { //if a 0 is encountered, reset the sum to 0
                    sum = 0;
                } else {
                    sum++;
                }
                prefix[row][col] = sum;
            }
        }

        int maxArea = INT_MIN;

        //for each row, calculate the maximum area of the histogram formed by the heights in that row
        for(auto row : prefix) {
            maxArea = max(maxArea, maxRectangleAreaHistogram(row));
        }

        return maxArea;
    }

    int maxRectangleAreaHistogram(vector<int> &heights) {
        int n = heights.size();
        vector<int> next = nse(heights);
        vector<int> prev = pse(heights);

        int maxArea = INT_MIN;
        for(int i = 0; i < n; i++) {
            int l = heights[i];
            if(next[i] == -1) 
                next[i] = n; //if next is -1, convert it to n
            int b = next[i] - prev[i] - 1;

            int area = l * b;
            maxArea = max(maxArea, area);
        }
        return maxArea;
    } 
    //we store indexes instead of values because we need to calculate the width of the rectangle using indexes. The width is calculated as next[i] - prev[i] - 1, where next[i] is the index of the next smaller element and prev[i] is the index of the previous smaller element.
    vector<int> nse(vector<int> &arr) {
        int n = arr.size();
        vector<int> ans(n, -1);
        stack<int> st;
        st.push(-1); //sentinel meaning "boundary reached, no smaller element exists"

        for(int i = n-1; i >= 0; i--) {
            // must check st.top() != -1 BEFORE dereferencing arr[st.top()] — the sentinel -1 isn't
            // a valid array index, so arr[-1] would be an out-of-bounds read (operator[] takes an
            // unsigned size type, so -1 silently becomes a huge index instead of erroring cleanly)
            while(!st.empty() && st.top() != -1 && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                ans[i] = st.top(); //either a real index, or -1 (sentinel = "no smaller element")

            st.push(i);
        }

        return ans;
    }

    vector<int> pse(vector<int> &arr) {
        int n = arr.size();
        vector<int> pse(n, -1);
        stack<int> st;
        st.push(-1); //sentinel meaning "boundary reached, no smaller element exists"

        for(int i=0; i < n; i++) {
            // same reasoning as nse(): guard against dereferencing the -1 sentinel
            while(!st.empty() && st.top() != -1 && arr[st.top()] >= arr[i])
                st.pop();

            if(!st.empty())
                pse[i] = st.top();

            st.push(i);
        }
        return pse;
    }
};
```

---

## Example

Consider `mat = [[1,0,1,0,0],[1,0,1,1,1],[1,1,1,1,1],[1,0,0,1,0]]`:

```text
Column-wise consecutive-1s heights, building the histogram matrix `prefix`:
row0: [1,0,1,0,0]
row1: [2,0,2,1,1]
row2: [3,1,3,2,2]
row3: [4,0,0,3,0]

Max histogram area per row:
row0=[1,0,1,0,0] -> max area 1
row1=[2,0,2,1,1] -> max area 3   (bars [2,1,1], width 3, min height 1)
row2=[3,1,3,2,2] -> max area 6   (bars at indices 2,3,4: heights [3,2,2], width 3, min height 2)
row3=[4,0,0,3,0] -> max area 4   (single bar of height 4)
```

`maxArea` returns **6** — the 2x3 block of `1`s spanning matrix rows 1-2, columns 2-4.

---

## Complexity

- **Time:** `O(n*m)` — building `prefix` is `O(n*m)`, and each row's histogram is solved in `O(m)` via the monotonic-stack `nse`/`pse`, for `n` rows total.
- **Space:** `O(n*m)` for `prefix`, plus `O(m)` per row for the stack-based helper arrays.

---

## Pattern to Remember

```text
prefix[row][col] = consecutive 1s ending at (row,col), counted upward in that column
for each row (as a histogram of heights):
  for each bar i: width = nextSmaller(i) - prevSmaller(i) - 1
  area = height[i] * width
answer = max area over all rows and bars

sentinel -1 on the monotonic stack always needs a `top() != -1` guard before dereferencing arr[top()]
```

### Key Idea

> **A 2D "largest all-1s rectangle" problem reduces to N instances of the 1D "largest rectangle in a histogram" problem — collapsing each column's run of 1s into a height turns the matrix into a stack of histograms, one per row, and the monotonic-stack technique solves each one in linear time.**
