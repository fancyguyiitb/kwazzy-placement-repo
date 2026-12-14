# Merge K Sorted Linked Lists

## Problem

Given `k` linked lists, each individually **sorted in ascending order**, merge all of them into **one sorted linked list** and return its head.

Examples:

```text
lists = [1->4->5, 1->3->4, 2->6] → 1->1->2->3->4->4->5->6
```

---

## Intuition

Merging two sorted lists is a classic `O(n)` two-pointer walk. Merging `k` of them one pair at a time works but is wasteful — repeatedly re-merging partial results.

Instead, at any point during the merge, the next node to output must be the **smallest current head** among all `k` lists. "Smallest of several candidates, updated as we go" → **min-heap**.

Keep one candidate per list in the heap (its current head). Pop the smallest, append it to the result, and if that list has more nodes, push its next node in as the new candidate from that list.

---

## Approach

1. Create a min-heap of `(value, Node*)` pairs: `priority_queue<pair<int,Node*>, vector<...>, greater<...>>` — ordered by value ascending.
2. Push the head node of every non-null list into the heap.
3. Use a `dummy` node and a `tail` pointer to build the merged list.
4. While the heap isn't empty:
   - Pop the pair with the smallest value — `(el, pntr)`.
   - Attach `pntr` to `tail->next`, advance `tail`.
   - If `pntr->next` exists, push `(pntr->next->data, pntr->next)` — that list's next candidate.
5. Return `dummy->next`.

Each node is pushed and popped from the heap exactly once, and the heap never holds more than `k` elements at a time (one per still-active list).

---

## Code

```cpp
/* Linked List Node Structure
class Node {
  public:
    int data;
    Node* next;
    Node(int x){
        data = x;
        next = nullptr;
    }
};
*/
class Solution {
  public:
    Node* mergeKLists(vector<Node*>& arr) {
        // create a min heap and add first node of all LLs into it
        priority_queue<pair<int, Node*>, vector<pair<int, Node*>>, greater<pair<int, Node*>>> pq;

        for(auto list : arr) {
            if(list)
                pq.push({list->data, list});
        }

        Node* dummy = new Node(-1);
        Node* tail = dummy;

        while(!pq.empty()) {
            auto [el, pntr] = pq.top();
            pq.pop();

            tail->next = pntr;
            tail = tail->next;

            if(pntr->next)
                pq.push({pntr->next->data, pntr->next});
        }

        return dummy->next;
    }
};
```

---

## Example

Consider `lists = [1->4->5, 1->3->4, 2->6]`:

```text
Initial heap (one head per list): {(1,L1), (1,L2), (2,L3)}

pop (1,L1) → result: 1        → push L1's next (4,L1)
pop (1,L2) → result: 1,1      → push L2's next (3,L2)
heap: {(2,L3), (3,L2), (4,L1)}

pop (2,L3) → result: 1,1,2    → push L3's next (6,L3)
heap: {(3,L2), (4,L1), (6,L3)}

pop (3,L2) → result: 1,1,2,3  → push L2's next (4,L2)
heap: {(4,L1), (4,L2), (6,L3)}

pop (4,L1) → result: ...,4    → L1 exhausted, nothing pushed
pop (4,L2) → result: ...,4,4  → L2 exhausted, nothing pushed
pop (6,L3) → result: ...,6    → L3 exhausted, nothing pushed
```

Answer → **1->1->2->3->4->4->5->6**.

---

## Complexity

- **Time:** `O(N log k)` — where `N` is the total number of nodes across all lists; each node does one push and one pop on a heap of size at most `k`.
- **Space:** `O(k)` — the heap holds at most one node per list at any time.

---

## Pattern to Remember

```text
min-heap seeded with 1 head per list
while heap not empty:
    pop smallest → append to result
    push that node's next (if it exists)
```

### Key Idea

> **A min-heap of "current candidate per list" always exposes the global minimum in O(log k) → merges k sorted lists in O(N log k) instead of repeated pairwise merges.**
