# Remove Duplicates From a Sorted Linked List

## Problem

Given a **sorted** linked list, remove all duplicate values so each distinct value appears only once, preserving order.

Examples:

```text
1 -> 1 -> 2 -> 3 -> 3 -> 3 → 1 -> 2 -> 3
```

This is the sorted-list counterpart to [Remove Duplicates From an Unsorted Linked List](../Remove%20duplicates%20from%20unsorted%20LL/readme.md) — same goal, much simpler approach, since sortedness guarantees every duplicate of a value sits immediately adjacent to it.

---

## Intuition

Because the list is sorted, duplicates of any value are always **consecutive** — there's no need to look further ahead or remember what's been seen (unlike the unsorted version, which needs a hash set for exactly that reason). A single pointer `curr` can check just its immediate neighbor: if `curr->next` has the same value, delete it and try again (since there might be a run of more than 2 duplicates); once the neighbor differs, `curr` is free to advance.

---

## Approach

1. `curr = head`.
2. While `curr` is non-null:
   - If `curr->next` exists and has the **same** value as `curr`: delete `curr->next` (unlink it, detach its `next` pointer for safety, then free it). **Don't advance `curr`** — there might be more duplicates still immediately following it.
   - Otherwise (no duplicate right next to `curr`): advance `curr = curr->next`.
3. Return `head`.

---

## Code

```cpp
class Solution {
  public:
    // Since the list is SORTED, every duplicate of curr's value is guaranteed to sit immediately
    // next to it — no need to look further ahead or track what's been seen (unlike the unsorted
    // version, which needs a hash set for exactly that reason).
    Node* removeDuplicates(Node* head) {
        Node* curr = head;
        
        while(curr) {
            if(curr->next && curr->data == curr->next->data) {
                Node* toDelete = curr->next;
                curr->next = toDelete->next;
                toDelete->next = nullptr;
                delete(toDelete);
            }
            //current node might also be duplicate, so only move curr ahead after dealing with all duplicates
            else
                curr = curr->next;
        }
        
        return head;
    }
};
```

---

## Example

Consider `1 -> 1 -> 2 -> 3 -> 3 -> 3` (nodes `a1, a2, b, c1, c2, c3`):

```text
curr=a1: a1.next=a2, same value(1) -> delete a2; a1->next=b. curr stays a1
curr=a1: a1.next=b, different(1 vs 2) -> curr=b
curr=b: b.next=c1, different(2 vs 3) -> curr=c1
curr=c1: c1.next=c2, same value(3) -> delete c2; c1->next=c3. curr stays c1
curr=c1: c1.next=c3, same value(3) -> delete c3; c1->next=null. curr stays c1
curr=c1: c1.next=null -> curr=null
loop ends
```

Final list: `a1(1) -> b(2) -> c1(3)` — `1 -> 2 -> 3`.

---

## Complexity

- **Time:** `O(n)` — each node is visited once; each deletion is `O(1)`.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
curr = head
while curr:
  if curr.next and curr.data == curr.next.data: delete curr.next (don't advance curr)
  else: curr = curr.next
```

### Key Idea

> **Sortedness turns "find all duplicates" from a lookup problem into a purely local, adjacent-pair check — no auxiliary memory needed, since any two equal values are guaranteed to be neighbors.**
