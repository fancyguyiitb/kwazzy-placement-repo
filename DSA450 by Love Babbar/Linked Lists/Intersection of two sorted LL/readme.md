# Intersection of Two Sorted Linked Lists

## Problem

Given two **sorted** linked lists, construct a new linked list containing only the values present in **both** — their intersection.

Examples:

```text
list1 = 1 -> 2 -> 3 -> 4 -> 6
list2 = 2 -> 4 -> 6 -> 8
→ 2 -> 4 -> 6
```

---

## Intuition

Since both lists are sorted, a single **merge-style two-pointer sweep** finds every common value without needing a hash set: compare the current nodes of both lists. If equal, that's a shared value — record it and advance both pointers. If not, whichever pointer is "behind" (pointing at the smaller value) can never match anything at or after the other pointer's current position, so it's always safe (and necessary) to advance it.

A brand-new node is created for each match, rather than re-linking existing nodes from either input list — this keeps both original lists completely unmodified.

---

## Approach

1. A dummy head node and `tail` pointer build up the result list.
2. Two pointers `p1`, `p2` walk `head1` and `head2`.
3. While both are non-null:
   - **Equal values**: append a new node with that value to the result, advance both `p1` and `p2`.
   - **`p1->data < p2->data`**: `p1`'s value is too small to match anything from `p2` onward — advance `p1`.
   - **`p1->data > p2->data`**: symmetric — advance `p2`.
4. Return `dummy->next` (skip the dummy).

---

## Code

```cpp
class Solution {
  public:
    // Merge-style two-pointer sweep over both SORTED lists: whichever pointer is behind (points at
    // the smaller value) can never match anything at the other pointer's current position or
    // earlier, so it's always safe to advance it. A NEW node is created for each match, rather than
    // re-linking existing nodes from either input list, so neither original list is mutated.
    Node* findIntersection(Node* head1, Node* head2) {
        Node* dummy = new Node(-1);
        Node* tail = dummy;

        Node* p1 = head1, *p2 = head2;

        while(p1 && p2) {
            if(p1->data == p2->data) {
                tail->next = new Node(p1->data);
                tail = tail->next;
                p1 = p1->next;
                p2 = p2->next;
            } else if(p1->data < p2->data) {
                p1 = p1->next; // p1's value too small to match anything at/after p2
            } else {
                p2 = p2->next; // p2's value too small to match anything at/after p1
            }
        }

        return dummy->next;
    }
};
```

---

## Example

Consider `list1 = 1 -> 2 -> 3 -> 4 -> 6`, `list2 = 2 -> 4 -> 6 -> 8`:

```text
p1=1, p2=2: 1<2 -> p1=2
p1=2, p2=2: equal -> append 2; p1=3, p2=4
p1=3, p2=4: 3<4 -> p1=4
p1=4, p2=4: equal -> append 4; p1=6, p2=6
p1=6, p2=6: equal -> append 6; p1=null, p2=8
p1 is null -> loop ends
```

`findIntersection` returns the list **`2 -> 4 -> 6`**.

---

## Complexity

- **Time:** `O(n + m)` — each pointer advances at most `n` and `m` times respectively.
- **Space:** `O(min(n, m))` for the output in the worst case (`O(1)` extra beyond the result itself, since original list nodes are never touched).

---

## Pattern to Remember

```text
p1, p2 over sorted head1, head2:
  p1.data == p2.data: append new node; advance both
  p1.data <  p2.data: advance p1   (p1 too small to match anything left in list2)
  p1.data >  p2.data: advance p2   (mirror case)
```

### Key Idea

> **Sortedness turns "find common elements between two lists" into a single linear merge sweep — the same pattern as finding the intersection of two sorted arrays, just walking linked-list `next` pointers instead of array indices.**
