# Reverse a Linked List

## Problem

Given the head of a singly linked list, reverse it so the last node becomes the first and vice versa.

Examples:

```text
1 -> 2 -> 3 -> 4 -> nullptr → 4 -> 3 -> 2 -> 1 -> nullptr
```

---

## Intuition

Two equivalent approaches:

- **Recursive**: reverse everything *after* the current node first (trusting the recursion to handle that smaller subproblem correctly), then fix up just the one link between the current node and what used to be its neighbor.
- **Iterative**: walk forward through the list once, flipping each node's `next` pointer to point *backward* (at the previously-visited node) instead of forward.

---

## Approach

**`reverseList(head)`** (recursive):

1. Base case: `0` or `1` nodes — already "reversed" trivially, return `head` as-is.
2. Recursively reverse everything after `head`: `revHead = reverseList(head->next)` — this returns the new head of the fully-reversed remainder (unchanged all the way up the recursion).
3. Fix the one link that recursion doesn't handle: `front` (= `head->next`, now the new *tail* of the reversed remainder) must point **back** to `head`.
4. `head` becomes the new *tail* of the whole reversed list, so its `next` must become `nullptr`.
5. Return `revHead` (the overall new head, found once at the base case and passed back up unchanged).

**`reverseListIterative(head)`** (iterative):

1. `prev = nullptr`, `curr = head`.
2. While `curr` isn't null: save `next = curr->next` (needed to continue the walk, since `curr->next` is about to be overwritten), flip `curr->next = prev`, then advance both `prev = curr` and `curr = next`.
3. Return `prev` — once `curr` runs out, `prev` is sitting at what used to be the last node, now the new head.

---

## Code

```cpp
class Solution {
  public:
    // Recursive: reverse everything AFTER head first (returning the reversed tail's new head,
    // which becomes the overall new head), then fix up the link between head and what used to be
    // its neighbor — head->next (now already reversed internally) needs to point BACK to head, and
    // head itself must become the new tail (next = nullptr).
    Node* reverseList(Node* head) {
        if(!head || !head->next) // 0 or 1 nodes are trivially already "reversed"
            return head;
            
        Node* revHead = reverseList(head->next);
        Node* front = head->next;
        front->next = head; // the node right after head now points back to head
        head->next = nullptr; // head becomes the new tail of the reversed list
        
        return revHead;
    }

    // Iterative: walk forward, flipping each node's `next` to point at the PREVIOUS node instead
    // of the next one — `next` is saved before overwriting curr->next, since it's needed to
    // continue the walk after the pointer is flipped.
    Node* reverseListIterative(Node* head) {
        Node* prev = nullptr;
        Node* curr = head;
        Node* next = nullptr;

        while(curr) {
            next = curr->next; // save before overwriting
            curr->next = prev; // flip the link
            prev = curr;
            curr = next;
        }

        return prev; // prev ends up at the old tail, now the new head
    }   
};
```

---

## Example

Consider `1 -> 2 -> 3 -> nullptr`, using `reverseListIterative`:

```text
prev=null, curr=1, next=null

iter1: next=1->next=2; 1->next=prev=null; prev=1; curr=2   [1->null, prev=1, curr=2]
iter2: next=2->next=3; 2->next=prev=1;    prev=2; curr=3   [2->1->null, prev=2, curr=3]
iter3: next=3->next=null; 3->next=prev=2; prev=3; curr=null [3->2->1->null, prev=3, curr=null]

curr is null -> loop ends, return prev=3
```

Result: `3 -> 2 -> 1 -> nullptr`.

---

## Complexity

- **Time:** `O(n)` for both versions — each node visited once.
- **Space:** `O(1)` extra for the iterative version; `O(n)` recursion stack for the recursive version.

---

## Pattern to Remember

```text
Iterative: prev=null, curr=head
while curr: next=curr.next; curr.next=prev; prev=curr; curr=next
return prev

Recursive: base case (0 or 1 nodes) returns as-is
  revHead = reverse(head.next)
  head.next.next = head; head.next = null
  return revHead
```

### Key Idea

> **Reversing a linked list is fundamentally about flipping each `next` pointer to point backward instead of forward — the iterative version does this directly in one pass, while the recursive version achieves the same result by trusting recursion to reverse the "rest" first and then fixing up just one link per call.**
