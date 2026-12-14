# Merge K Sorted Linked Lists

## Problem

Given an array of `k` sorted linked lists, merge them all into one sorted linked list.

Examples:

```text
arr = [1->4->5, 1->3->4, 2->6]
→ 1->1->2->3->4->4->5->6
```

---

## Intuition

Generalizes the classic "merge two sorted lists" to `k` lists using a **min-heap**: at any point during the merge, the smallest value not yet placed into the output must be the current head of *one* of the `k` lists — since each list is individually sorted, nothing further along in any list can be smaller than its own current head. So it's enough to keep just the `k` current heads in a min-heap; repeatedly pop the global minimum, append it to the result, and push its successor (the new head of whichever list it came from) back into the heap.

---

## Approach

1. **`Compare`**: a custom comparator for `priority_queue<Node*>`. `std::priority_queue` is a **max-heap** by default (ordered via `std::less`); returning `a->data > b->data` inverts that ordering, making the queue behave as a **min-heap** — exactly what's needed to always have the smallest current head on top.
2. **`mergeKLists(arr)`**:
   - Push every list's head into the min-heap `pq` (skipping any `nullptr` entries for empty lists).
   - Use a **dummy head node** for the result — this avoids special-casing "is this the first node attached" when building the merged list.
   - While the heap isn't empty: pop the current minimum node, append it to the result (`tail->next = top`, advance `tail`), and if that node has a successor in its original list, push the successor into the heap (maintaining the "heap always holds the current head of each still-active list" invariant).
3. Return `dummy->next` (skip the dummy itself).

---

## Code

```cpp
// std::priority_queue is a MAX-heap by default (using std::less). Returning `a->data > b->data`
// here inverts that ordering, making the queue behave as a MIN-heap — exactly what's needed to
// always pop the smallest head node across all k lists next.
class Compare{
    public: 
        bool operator()(Node* a, Node* b) {
            return a->data > b->data;
        }
};
class Solution {
  public:
    // k-way merge via min-heap: at any point, the smallest not-yet-emitted node across ALL k lists
    // must be the current head of one of them (each list is individually sorted) — so keeping just
    // the k current heads in the heap is enough; popping the global min and pushing its successor
    // maintains that invariant one step at a time.
    Node* mergeKLists(vector<Node*>& arr) {
        //cretae min heap to store LL nodes
        priority_queue<Node*, vector<Node*>, Compare> pq;
        for(auto list : arr)
            if(list) // skip empty lists; only non-null heads can be compared/ordered
                pq.push(list);
                
        Node* dummy = new Node(-1); // dummy head avoids special-casing the first node attached
        Node* tail = dummy;
                
        while(!pq.empty()) {
            Node* top = pq.top();
            pq.pop();
            
            tail->next = top; // append the current global-minimum node to the merged result
            tail = tail->next;
            
            if(top->next) // that list still has more nodes; re-enter its new head into the heap
                pq.push(top->next);
        }
        
        return dummy->next;
    }
};
```

---

## Example

Consider `arr = [1->4->5, 1->3->4, 2->6]` (3 lists):

```text
Initial heap: {1(list1), 1(list2), 2(list3)}

pop 1(list1) -> result: 1;              push list1's next (4) -> heap: {1(list2), 2(list3), 4(list1)}
pop 1(list2) -> result: 1,1;            push list2's next (3) -> heap: {2(list3), 3(list2), 4(list1)}
pop 2(list3) -> result: 1,1,2;          push list3's next (6) -> heap: {3(list2), 4(list1), 6(list3)}
pop 3(list2) -> result: 1,1,2,3;        push list2's next (4) -> heap: {4(list1), 4(list2), 6(list3)}
pop 4(list1) -> result: 1,1,2,3,4;      list1 exhausted, nothing pushed -> heap: {4(list2), 6(list3)}
pop 4(list2) -> result: 1,1,2,3,4,4;    push list2's next (5) -> heap: {5(list2), 6(list3)}
pop 5(list2) -> result: 1,1,2,3,4,4,5;  list2 exhausted -> heap: {6(list3)}
pop 6(list3) -> result: 1,1,2,3,4,4,5,6; list3 exhausted -> heap empty
```

`mergeKLists` returns the list **`1->1->2->3->4->4->5->6`**.

---

## Complexity

- **Time:** `O(N log k)` where `N` is the total number of nodes across all lists — each node is pushed and popped from the heap once, each heap operation costing `O(log k)` (the heap never holds more than `k` elements at a time).
- **Space:** `O(k)` for the heap; the merged list itself reuses the existing nodes (no extra node allocation beyond the one dummy node).

---

## Pattern to Remember

```text
push every list's head into a min-heap
while heap not empty:
  pop the minimum node, append it to the result
  if it has a successor in its own list, push that successor
```

### Key Idea

> **"Merge k sorted sequences" generalizes "merge 2 sorted sequences" by replacing the two-pointer comparison with a min-heap holding one candidate per sequence — the heap always knows the global minimum among all currently-exposed candidates in O(log k), which is exactly the k-way extension of "compare the two fronts and take the smaller."**
