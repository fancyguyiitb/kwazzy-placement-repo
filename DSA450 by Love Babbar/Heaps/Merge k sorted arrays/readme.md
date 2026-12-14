# Merge K Sorted Arrays

## Problem

Given a matrix `mat` where each row is a **sorted array**, merge all rows into a single **sorted array**.

Examples:

```text
mat = [[1,3,5,7],
       [2,4,6,8],
       [0,9,10,11]]
→ [0,1,2,3,4,5,6,7,8,9,10,11]
```

---

## Intuition

This is structurally identical to [merging k sorted linked lists](../Merge%20K%20sorted%20LLs/readme.md) — instead of a "next pointer" to advance within a list, we track a `(row, col)` position to advance within an array.

At any point, the next smallest element overall must be the current front element of **some** row. "Smallest among several tracked candidates, one per row, updated as we consume" → **min-heap**.

---

## Approach

1. Define a `Node(data, row, col)` — the value plus where it lives in `mat`.
2. Define a comparator so the heap orders by `data` ascending (min-heap via `priority_queue<Node, vector<Node>, Compare>`).
3. Push the **first element of every non-empty row** (`col = 0`) into the heap.
4. While the heap isn't empty:
   - Pop the smallest node, append its `data` to `ans`.
   - If `col + 1` is still within that row's bounds, push `(mat[row][col+1], row, col+1)` — the next candidate from that same row.
5. Return `ans`.

Each element across all rows is pushed and popped from the heap exactly once; the heap holds at most one candidate per row at any time.

---

## Code

```cpp
// create a node class to store the data, row, and column of the element
class Node {
  public:
    int data;
    int row;
    int col;
    Node(int data, int row, int col) {
        this->data = data;
        this->row = row;
        this->col = col;
    }
};

class Compare {
  public:
    bool operator()(Node a, Node b) {
        return a.data > b.data;
    }
};

class Solution {
  public:
    vector<int> mergeArrays(vector<vector<int>> &mat) {
        // create a min heap and add first element of all arrays into it
        priority_queue<Node, vector<Node>, Compare> pq;

        for(int i = 0; i < mat.size(); i++) {
            if(mat[i].size() > 0) {
                pq.push(Node(mat[i][0], i, 0));
            }
        }

        // while the heap is not empty, pop the smallest element and add it to the result
        vector<int> ans;

        while(!pq.empty()) {
            auto top = pq.top();
            pq.pop();

            // add the data to the result
            ans.push_back(top.data);

            // if the next element of the array is not out of bounds, add it to the heap
            if(top.col + 1 < mat[top.row].size()) {
                pq.push(Node(mat[top.row][top.col + 1], top.row, top.col + 1));
            }
        }

        return ans;
    }
};
```

---

## Example

Consider `mat = [[1,3,5], [2,4,6], [0,9]]`:

```text
Initial heap (row 0 element of each row): {(1,r0,c0), (2,r1,c0), (0,r2,c0)}

pop (0,r2,c0) → ans=[0]     → push (9,r2,c1)
heap: {(1,r0,c0), (2,r1,c0), (9,r2,c1)}

pop (1,r0,c0) → ans=[0,1]   → push (3,r0,c1)
heap: {(2,r1,c0), (3,r0,c1), (9,r2,c1)}

pop (2,r1,c0) → ans=[0,1,2] → push (4,r1,c1)
heap: {(3,r0,c1), (4,r1,c1), (9,r2,c1)}

pop (3,r0,c1) → ans=[...,3] → push (5,r0,c2)
pop (4,r1,c1) → ans=[...,4] → push (6,r1,c2)
pop (5,r0,c2) → ans=[...,5] → row0 exhausted
pop (6,r1,c2) → ans=[...,6] → row1 exhausted
pop (9,r2,c1) → ans=[...,9] → row2 exhausted
```

Answer → **[0,1,2,3,4,5,6,9]**.

---

## Complexity

- **Time:** `O(N log k)` — where `N` is the total number of elements across all rows and `k` is the number of rows; each element does one push/pop on a heap of size at most `k`.
- **Space:** `O(k)` — the heap holds at most one candidate per row at a time (plus `O(N)` for the output).

---

## Pattern to Remember

```text
min-heap seeded with (row[i][0], i, 0) for every row i
while heap not empty:
    pop smallest → append to result
    push that row's next element, (row, col+1), if it exists
```

### Key Idea

> **Same idea as merging k sorted linked lists — a min-heap of "current candidate per row" always exposes the global minimum in O(log k), giving O(N log k) instead of repeated pairwise merges.**
