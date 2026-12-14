# Kth Smallest Element in an Array

## Problem

Given an array `arr` and an integer `k`, find the **`k`th smallest element**.

Examples:

```text
arr = [7, 10, 4, 3, 20, 15], k = 3 → 7
arr = [7, 10, 4, 3, 20, 15], k = 4 → 10
```

---

## Intuition

Sorting is `O(n log n)` for a value we could get more cheaply.

Keep a **max-heap of size `k`**: at every point it holds the `k` smallest elements seen *so far*, with the **largest of those `k`** sitting at the top.

- Any new element gets pushed in.
- If the heap now has more than `k` elements, the current maximum (top) can't be among the `k` smallest anymore (since there are already `k` smaller-or-equal candidates without it) — pop it.

Once the whole array is processed, the heap holds exactly the `k` smallest elements, and its top — the largest among them — **is the kth smallest** overall.

---

## Approach

1. Create a max-heap: `priority_queue<int>` (default max-heap in C++).
2. For each element in `arr`:
   - Push it onto the heap.
   - While heap size `> k`, pop the top (current max) — it's excluded from the k smallest.
3. After processing all elements, `pq.top()` is the `k`th smallest element.

---

## Code

```cpp
class Solution {
  public:
    int kthSmallest(vector<int> &arr, int k) {
        priority_queue<int> pq;

        for(int el : arr) {
            pq.push(el);

            while(pq.size() > k)
                pq.pop();
        }

        return pq.top();
    }
};
```

---

## Example

Consider `arr = [7, 10, 4, 3, 20, 15], k = 3`:

```text
push 7   → pq={7}
push 10  → pq={7,10}
push 4   → pq={4,7,10}
push 3   → pq={3,4,7,10} → size>3 → pop 10 → pq={3,4,7}
push 20  → pq={3,4,7,20} → pop 20 → pq={3,4,7}
push 15  → pq={3,4,7,15} → pop 15 → pq={3,4,7}
```

`pq.top()` = **7** → the 3rd smallest element.

---

## Complexity

- **Time:** `O(n log k)` — each of the `n` elements does at most one push/pop on a heap of size `≤ k`.
- **Space:** `O(k)` — heap holds at most `k` elements.

---

## Pattern to Remember

```text
maintain max-heap of size k
  ├─ push new element
  └─ size > k → pop the max (largest of current bottom-k is discarded)

heap top at the end == the kth smallest element
```

### Key Idea

> **A size-capped max-heap keeps exactly the k smallest elements seen so far; its top is the answer — O(n log k) instead of a full O(n log n) sort.**
