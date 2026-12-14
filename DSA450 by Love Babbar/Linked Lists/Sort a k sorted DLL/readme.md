# Sort a K-Sorted (Nearly Sorted) Doubly Linked List

## Problem

Given a doubly linked list where every element is at most `k` positions away from its correct sorted position, sort it efficiently (better than a general `O(n log n)` sort).

Examples:

```text
2 <-> 1 <-> 4 <-> 3, k=1 → 1 <-> 2 <-> 3 <-> 4
```

---

## Intuition

Because no element is more than `k` positions from its final sorted spot, the **true minimum of the whole remaining list is always within the next `k+1` elements**. A **min-heap of size `k+1`** exploits this: seed it with the first `k+1` nodes, then repeatedly pop the minimum (guaranteed correct — it can't be beaten by anything still unseen, since anything unseen is more than `k` positions from where it needs to be) and push in the next unprocessed node, maintaining a sliding window of `k+1` candidates.

---

## Approach

1. **`Compare`**: inverts `priority_queue`'s default max-heap ordering into a min-heap (`a->data > b->data`), so `pq.top()` is always the smallest remaining candidate.
2. **Seed the heap**: push the first `k+1` nodes (or fewer, if the list is shorter).
3. **Build the new list**: repeatedly pop the minimum (`smallest`) and append it:
   - First node: becomes `newHead` — both its `next` **and** `prev` must be reset to `nullptr`, since it's plucked from somewhere in the original list and its old `prev` pointer is now stale.
   - Subsequent nodes: link `last->next = smallest`, `smallest->prev = last`, standard doubly-linked append.
   - After each pop, push the next unprocessed node (if any) to keep the window at `k+1` candidates.
4. Terminate the list: `last->next = nullptr`.

---

## Bug found and fixed

When initializing `newHead`, the code reset `next` to `nullptr` but **never reset `prev`**. Since `smallest` (the node becoming the new head) could be any node originally plucked from the middle of the list, its `prev` pointer still pointed at whatever preceded it in the *original* list — a stale, generally incorrect link in the *rebuilt* list.

Confirmed via testing: for the 1-sorted DLL `2<->1<->4<->3`, sorting it correctly produced the forward order `1->2->3->4`, but `newHead->prev` was left pointing at a *later* node in the new list (specifically, at the node that's now the new head's `next`) — creating an actual **cycle** in the backward direction. Walking `prev` from the tail produced `4 3 2 1 2 1 2 1 ...` forever instead of terminating at `nullptr`.

Fixed by adding `newHead->prev = nullptr;` alongside the existing `next` reset. Re-verified: `newHead->prev` is now correctly `nullptr`, and backward traversal from the tail correctly terminates (`4 3 2 1`, then `nullptr`).

---

## Code

```cpp
class Solution {
  public:
    class Compare {
        public:
            bool operator()(Node* a, Node* b) {
                return a->data > b->data;
            }
    };
    Node* sortKSortedDLL(Node* head, int k) {
        if(!head)
            return nullptr;
            
        //cretae a min heap of k+1 size
        priority_queue<Node*, vector<Node*>, Compare> pq;
        
        //push first k + 1 elements into the min heap
        Node* curr = head;
        for(int i=0; i <= k; i++) {
            if(curr) {
                pq.push(curr);
                curr = curr->next;
            }
        }
        
        Node* newHead = nullptr, *last = nullptr;
        
        while(!pq.empty()) {
            Node* smallest = pq.top();
            pq.pop();
            
            //if this is the first node, we must initialise head with it
            if(!newHead) {
                newHead = smallest;
                newHead->next = nullptr;
                // BUG FIX: must also reset prev to nullptr — `smallest` is some node plucked from
                // the middle of the original list, so its `prev` still points at whatever preceded
                // it there. Left unset, this becomes a genuinely incorrect (and in general cyclic)
                // backward link once the list is rebuilt. Confirmed via testing: for a 1-sorted DLL
                // 2<->1<->4<->3, sorting it left the new head's `prev` pointing at a later node in
                // the new list, so walking `prev` from the tail looped forever instead of reaching
                // nullptr.
                newHead->prev = nullptr;
                last = newHead;
            }
            
            //else, append to the new list
            else {
                last->next = smallest;
                smallest->prev = last;
                last = smallest;
            }
            
            //push the next element into the PQ
            if(curr) {
                pq.push(curr);
                curr = curr->next;
            }
        }
        //point last node to null
        last->next = nullptr;
        
        return newHead;
        
    }
};
```

---

## Example

Consider `2 <-> 1 <-> 4 <-> 3`, `k = 1` (nodes `A(2), B(1), C(4), D(3)`):

```text
seed heap with first k+1=2 nodes: {A(2), B(1)}, curr=C

pop B(1): newHead=B, B.next=null, B.prev=null, last=B
  push C(4): heap={A(2), C(4)}, curr=D

pop A(2): last(B).next=A; A.prev=B; last=A
  push D(3): heap={C(4), D(3)}, curr=null

pop D(3): last(A).next=D; D.prev=A; last=D
  curr is null, nothing to push

pop C(4): last(D).next=C; C.prev=D; last=C
  heap empty

last(C).next = null
```

`sortKSortedDLL` returns `newHead = B`, forward: `1 -> 2 -> 3 -> 4`, backward from `C`: `4 -> 3 -> 2 -> 1 -> nullptr` — correctly terminated in both directions.

---

## Complexity

- **Time:** `O(n log k)` — each of the `n` nodes is pushed and popped from a heap that never holds more than `k+1` elements.
- **Space:** `O(k)` for the heap; nodes are re-linked in place, no new node allocation.

---

## Pattern to Remember

```text
seed a size-(k+1) min-heap with the first k+1 nodes
while heap not empty:
  pop the minimum, append it to the result (resetting BOTH next and prev on the very first append)
  push the next unprocessed node, if any
```

### Key Idea

> **A bound on how far out of place any element can be ("k-sorted") directly bounds how large a lookahead window is needed to always find the true next-smallest element — turning what looks like a full sort into an `O(n log k)` bounded-heap problem. And whenever rebuilding a doubly linked list from scratch, both directions' pointers need explicit resetting at the boundary (the new head's `prev`, the new tail's `next`), not just the one being actively built.**
