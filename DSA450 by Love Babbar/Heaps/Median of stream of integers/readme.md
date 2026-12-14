# Median of a Stream of Integers

## Problem

Given a stream of integers arriving one at a time, output the **median of all elements seen so far**, after each new element is inserted.

Examples:

```text
stream: 5, 15, 1, 3

after 5           → median = 5
after 5, 15       → median = 10  (avg of 5, 15)
after 5, 15, 1    → median = 5
after 5, 15, 1, 3 → median = 4   (avg of 3, 5)
```

---

## Intuition

Recomputing the median from scratch (sort + pick middle) after every insertion is `O(n log n)` per element.

Key idea: split the numbers seen so far into two halves —

- a **max-heap** holding the **smaller half** (its top is the largest of the small half),
- a **min-heap** holding the **larger half** (its top is the smallest of the large half).

Keep the two halves **balanced in size** (equal, or max-heap has exactly one extra). Then the median is always derivable from just the two tops:

- Equal sizes → median = average of both tops.
- Max-heap has one extra → median = max-heap's top alone.

Each insertion only needs `O(log n)` heap work (push/pop) to route the new number to the correct half and rebalance — no full re-sort needed.

---

## Approach

For each incoming `num`, first determine which of three balance states we're in, then act accordingly. Also track `median` incrementally rather than recomputing from the heaps each time (a minor optimization/quirk of this implementation — see the Note below).

**`getCase`:** compares heap sizes.

- **Case 0 — sizes equal:**
  - If `num > median`, push to `minHeap`; new median = `minHeap.top()`.
  - Else, push to `maxHeap`; new median = `maxHeap.top()`.
  - (Pushing to whichever heap makes it 1 larger, and that heap's top becomes the new single-middle element.)

- **Case 1 — `maxHeap` larger:**
  - If `num > median`, it belongs in the larger half → push directly to `minHeap` (this rebalances sizes to equal).
  - Else, `num` belongs in the smaller half, but pushing it there would make `maxHeap` too far ahead → pop `maxHeap`'s top, push it into `minHeap`, then push `num` into `maxHeap` (net effect: rebalances while keeping `num` in the correct half).
  - New median = average of both tops (sizes are now equal).

- **Case 2 — `minHeap` larger:** symmetric to Case 1, with roles of `maxHeap`/`minHeap` and the comparison (`num < median`) swapped.

---

## Code

```cpp
class Solution {
  public:
    vector<double> getMedian(vector<int> &arr) {
        vector<double> ans;

        // create a max heap for the smaller half and a min heap for the larger half
        priority_queue<int> maxHeap;
        priority_queue<int, vector<int>, greater<int>> minHeap;

        double median = 0;

        for(int i = 0; i < arr.size(); i++) {
            int num = arr[i];
            getMedian(num, maxHeap, minHeap, median);
            ans.push_back(median);
        }

        return ans;
    }

    void getMedian(int num, priority_queue<int>& maxHeap, priority_queue<int, vector<int>, greater<int>>& minHeap, double& median) {
        int solveCase = getCase(maxHeap, minHeap);
        switch(solveCase) {

            // size of max heap is equal to size of min heap
            case 0:
                // if number is greater than median, push it to the min heap
                if(num > median) {
                    minHeap.push(num);
                    // median will be top of min heap
                    median = minHeap.top();
                }
                else {
                    // if number is smaller than median, push it to the max heap
                    maxHeap.push(num);
                    // median will be top of max heap
                    median = maxHeap.top();
                }
                break;

            // size of max heap is greater than size of min heap
            case 1:
                // if number is greater than median, we push into the min heap
                if(num > median) {
                    minHeap.push(num);
                }
                else {
                    // we pop from max heap and push to min heap
                    minHeap.push(maxHeap.top());
                    maxHeap.pop();
                    maxHeap.push(num);
                }
                // median will be average of top of max heap and top of min heap
                median = (maxHeap.top() + minHeap.top()) / 2.0;
                break;

            // size of min heap is greater than size of max heap
            case 2:
                // if number is smaller than median, we push into the max heap
                if(num < median) {
                    maxHeap.push(num);
                }
                else {
                    // we pop from min heap and push to max heap
                    maxHeap.push(minHeap.top());
                    minHeap.pop();
                    minHeap.push(num);
                }
                // median will be average of top of max heap and top of min heap
                median = (maxHeap.top() + minHeap.top()) / 2.0;
                break;
        }
    }

    int getCase(priority_queue<int>& maxHeap, priority_queue<int, vector<int>, greater<int>>& minHeap) {
        if(maxHeap.size() == minHeap.size())
            return 0;
        else if(maxHeap.size() > minHeap.size())
            return 1;
        else
            return 2;
    }
};
```

> **Note:** using `num > median` / `num < median` to decide the target heap (instead of comparing against a heap's top directly) is a common simplification — it works because `median` is always kept in sync with the current tops, but it's worth being aware this comparison is against the *tracked median value*, not a fresh heap peek.

---

## Example

Consider `arr = [5, 15, 1, 3]`, walking through case-by-case:

```text
num=5:  sizes equal (0,0) → case 0. 5 > median(0) → push minHeap={5}
        median = minHeap.top() = 5
        ans = [5]

num=15: maxHeap=0, minHeap=1 → case 2. 15 < median(5)? no
        → push maxHeap(minHeap.top()=5), pop minHeap, push 15 to minHeap
        maxHeap={5}, minHeap={15}
        median = (5+15)/2 = 10
        ans = [5, 10]

num=1:  sizes equal (1,1) → case 0. 1 > median(10)? no
        → push maxHeap: maxHeap={5,1}, top=5
        median = maxHeap.top() = 5
        ans = [5, 10, 5]

num=3:  maxHeap=2, minHeap=1 → case 1. 3 > median(5)? no
        → push minHeap(maxHeap.top()=5), pop maxHeap, push 3 to maxHeap
        maxHeap={3,1}, minHeap={5,15}
        median = (3+5)/2 = 4
        ans = [5, 10, 5, 4]
```

Answer → **[5, 10, 5, 4]**.

---

## Complexity

- **Time:** `O(log n)` per insertion (heap push/pop), `O(n log n)` total for a stream of `n` numbers.
- **Space:** `O(n)` — the two heaps together hold every number seen so far.

---

## Pattern to Remember

```text
maxHeap (smaller half, top = largest of small half)
minHeap (larger half,  top = smallest of large half)

keep sizes balanced (equal, or maxHeap ahead by 1)
median = maxHeap.top()                    if maxHeap ahead by 1
       = avg(maxHeap.top(), minHeap.top()) if sizes equal
```

### Key Idea

> **Two balanced heaps — a max-heap for the lower half, a min-heap for the upper half — keep the median always at the boundary between them, reachable in O(1) with O(log n) maintenance per insertion.**
