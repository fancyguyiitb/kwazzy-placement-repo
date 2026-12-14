# K Largest Elements in an Array

## Problem

Given an array `arr` and an integer `k`, return the **`k` largest elements**, sorted in **ascending** order.

Examples:

```text
arr = [1, 23, 12, 9, 30, 2, 50], k = 3 → [23, 30, 50]
arr = [11, 5, 12, 45], k = 2          → [12, 45]
```

---

## Intuition

Sorting the whole array is `O(n log n)`. But we only need the top `k`, not a full order.

Keep a **min-heap of size `k`**: at every point it holds the `k` largest elements seen *so far*, with the smallest of them at the top. When a new element arrives:

- If the heap has fewer than `k` elements, or the new element beats the current smallest (the top), it belongs in the top-`k` set.
- Pushing it and then trimming back down to size `k` (by popping the min) keeps the heap always holding exactly the `k` largest elements seen so far.

At the end, the heap's `k` elements *are* the answer — popping them off a min-heap comes out in **ascending order** automatically.

---

## Approach

1. Create a min-heap: `priority_queue<int, vector<int>, greater<int>>`.
2. For each element in `arr`:
   - Push it onto the heap.
   - While heap size `> k`, pop the top (the current minimum) — discarding it since it can't be among the k largest once k+1 candidates are present.
3. After processing all elements, the heap holds exactly the `k` largest values, min at top.
4. Pop all of them into `ans` — this comes out **smallest to largest** naturally (since we pop the min each time), so no separate ascending sort is needed... but since we want to *return* ascending and popping a min-heap already yields ascending order as we pop, we just collect into `ans` in pop order and reverse only if the target order differs.

Note: this implementation collects pop order (ascending, min-heap) then reverses it — meaning the **final returned order in this code is descending → then reversed → ascending** again. Walk through the example below to see the actual order produced.

---

## Code

```cpp
class Solution {
  public:
    vector<int> kLargest(vector<int>& arr, int k) {
        // brute: sort the array, return kth largest
        // optimal: use minheap

        priority_queue<int, vector<int>, greater<int>> pq;

        for(int el : arr) {
            pq.push(el);

            while(pq.size() > k)
                pq.pop();
        }

        vector<int> ans;
        while(!pq.empty()) {
            ans.push_back(pq.top());
            pq.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
```

---

## Example

Consider `arr = [1, 23, 12, 9, 30, 2, 50], k = 3`:

```text
push 1   → pq={1}
push 23  → pq={1,23}
push 12  → pq={1,12,23}
push 9   → pq={1,9,12,23} → size>3 → pop 1 → pq={9,12,23}
push 30  → pq={9,12,23,30} → pop 9 → pq={12,23,30}
push 2   → pq={2,12,23,30} → pop 2 → pq={12,23,30}
push 50  → pq={12,23,30,50} → pop 12 → pq={23,30,50}
```

Popping the min-heap gives `23, 30, 50` (ascending) → `ans = [23, 30, 50]` → after `reverse`, `ans = [50, 30, 23]`.

So the code as written returns **descending** order (`[50, 30, 23]`); drop the `reverse` call if ascending output is required, since popping a min-heap already yields ascending order.

---

## Complexity

- **Time:** `O(n log k)` — each of the `n` elements does at most one push/pop on a heap of size `≤ k`.
- **Space:** `O(k)` — heap and answer hold at most `k` elements.

---

## Pattern to Remember

```text
maintain min-heap of size k
  ├─ push new element
  └─ size > k → pop the min (smallest of current top-k is discarded)

heap at the end == the k largest elements, min at top
```

### Key Idea

> **A size-capped min-heap keeps exactly the k largest elements seen so far, trading O(n log n) full sort for O(n log k).**
