# Minimum Cost of Connecting Ropes

## Problem

Given `n` ropes of different lengths, connect all of them into **one rope** with **minimum total cost**, where the cost of connecting two ropes equals the **sum of their lengths**.

Examples:

```text
arr = [4, 3, 2, 6] → 29
  connect 2+3=5 (cost 5), connect 5+4=9 (cost 9), connect 9+6=15 (cost 15)
  total = 5+9+15 = 29

arr = [1, 8, 3, 5]  → 30
```

---

## Intuition

Every connection's cost gets added into the total again every time that merged rope is connected further. So a length that gets picked early — and ends up part of many later merges — is charged multiple times over.

To minimize total cost, always merge the **two smallest** ropes available at each step: this keeps small values "cheap" and delays the largest values from being re-summed repeatedly. (This is exactly the greedy strategy behind Huffman coding.)

"Repeatedly grab the two smallest, from a set that keeps changing" → **min-heap**.

---

## Approach

1. Edge case: `0` or `1` rope needs no connecting → cost `0`.
2. Push all rope lengths into a min-heap.
3. While more than one rope remains:
   - Pop the two smallest, `a` and `b`.
   - `cost = a + b`; add it to `totalCost`.
   - Push the merged rope (`cost`) back into the heap as a new candidate.
4. Return `totalCost`.

The loop runs `n-1` times (each merge reduces the rope count by one), and each iteration does `O(log n)` heap work.

---

## Code

```cpp
class Solution {
  public:
    int minCost(vector<int>& arr) {
        // pick the smallest two, add and push back to the heap
        if(arr.size() == 0 || arr.size() == 1)
            return 0;

        priority_queue<int, vector<int>, greater<int>> pq;

        for(int el : arr)
            pq.push(el);

        int totalCost = 0;
        while(pq.size() > 1) {
            int a = pq.top(); pq.pop();
            int b = pq.top(); pq.pop();

            int cost = a + b;
            totalCost += cost;
            pq.push(cost);
        }

        return totalCost;
    }
};
```

---

## Example

Consider `arr = [4, 3, 2, 6]`:

```text
heap: {2,3,4,6}

pop 2, pop 3 → cost=5, totalCost=5
push 5 → heap: {4,5,6}

pop 4, pop 5 → cost=9, totalCost=14
push 9 → heap: {6,9}

pop 6, pop 9 → cost=15, totalCost=29
push 15 → heap: {15}, loop ends (size==1)
```

Answer → **29**.

---

## Complexity

- **Time:** `O(n log n)` — building the heap is `O(n)`, and each of the `n-1` merges does `O(log n)` push/pop work.
- **Space:** `O(n)` — the heap holds at most `n` values at a time.

---

## Pattern to Remember

```text
min-heap of rope lengths
while more than 1 rope left:
    pop 2 smallest → a, b
    cost = a + b → add to totalCost
    push cost back (merged rope re-enters as a candidate)
```

### Key Idea

> **Always merge the two currently-smallest ropes (min-heap) to avoid repeatedly re-summing large values — the same greedy idea behind Huffman coding.**
