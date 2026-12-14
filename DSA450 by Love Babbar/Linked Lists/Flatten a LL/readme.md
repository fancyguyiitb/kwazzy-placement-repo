# Flatten a Multilevel Linked List

## Problem

Given a linked list where each node has a `next` pointer (connecting it horizontally to the next "column" head) and a `bottom` pointer (connecting it vertically within its own column, which is already sorted), flatten the whole structure into a **single sorted list**, linked via `bottom` only.

Examples:

```text
5 -> 10 -> 19 -> 28
|    |     |     |
7    20    22    35
|          |     |
8          50    40
|                |
30               45

→ 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50
```

---

## Intuition

Each column (reached by following `next` from the head) is already individually sorted along its own `bottom` chain — it's essentially a pre-sorted list waiting to be merged. This is a **merge-sort-shaped** divide and conquer: recursively flatten everything from the *second* column onward into one combined sorted chain, then merge that with the first column's own chain. Two sorted lists always merge into one sorted list, so repeating this pairwise merge across every column produces the fully flattened result.

---

## Approach

**`flatten(head)`:**

1. Base case: `head` is null, or it's the only column (`head->next == nullptr`) — it's already its own flattened (sorted, via `bottom`) list.
2. `head1 = head` (the first column), `nextHead = head->next` (everything from the second column onward).
3. **Disconnect** `head1->next = nullptr` — this only severs the *horizontal* link out of the first column's head; `head1`'s own `bottom` chain (its vertical sorted list) is completely untouched.
4. Recursively flatten everything from `nextHead` onward: `head2 = flatten(nextHead)`.
5. Merge the first column's chain (`head1`) with the already-flattened rest (`head2`), and return the result.

**`merge(a, b)`:** standard two-pointer merge of two sorted lists — but linked via `bottom` instead of `next`, since the final flattened structure is meant to be a single `bottom`-chain. Uses a dummy node + `tail` pointer to build the result, then appends whichever list still has leftover nodes once the other is exhausted.

---

## Code

```cpp
class Solution {
  public:
    // Recursive, merge-sort-style flatten: each column (reached via `next`) is already individually
    // sorted along its own `bottom` chain. Recursively flatten everything from the SECOND column
    // onward into one single sorted `bottom`-chain, then merge that with the first column's own
    // chain — same divide-and-conquer shape as merge sort, just merging on `bottom` instead of
    // comparing/recursing on array halves.
    Node* flatten(Node* head) {
        if(!head || head->next == nullptr)
            return head;

        Node* head1 = head;
        Node* nextHead = head->next;
        // Disconnect the next pointer to avoid cycles — this only severs the HORIZONTAL link out of
        // this column's head; head1's own `bottom` chain (its vertical sorted list) is untouched.
        head1->next = nullptr;
        Node* head2 = flatten(nextHead);

        return merge(head1, head2);
    }

    // function to merge two sorted linked lists, linked via `bottom` (not `next`) — the final
    // flattened structure is a single chain of `bottom` pointers
    Node* merge(Node* a, Node* b) {
        if(!a)
            return b;
        if(!b)
            return a;

        Node* dummy = new Node(0);
        Node* tail = dummy;
        Node* p1 = a;
        Node* p2 = b;

        while(p1 && p2) {
            if(p1->data < p2->data) {
                tail->bottom = p1;
                p1 = p1->bottom;
            } else {
                tail->bottom = p2;
                p2 = p2->bottom;
            }
            tail = tail->bottom;
        }

        // Append any remaining nodes from either list
        if(p1)
            tail->bottom = p1;
        if(p2)
            tail->bottom = p2;

        return dummy->bottom;
    }
};
```

---

## Example

Consider a simplified structure: `5 -> 10 -> 19` with columns `[5,7,8]`, `[10,20]`, `[19,22,50]` (via `bottom`):

```text
flatten(5): head1=5 (column [5,7,8]), nextHead=10, disconnect 5->next
  head2 = flatten(10):
    head1'=10 (column [10,20]), nextHead'=19, disconnect 10->next
    head2' = flatten(19) = 19 (base case, only one column left) -> column [19,22,50]
    merge([10,20], [19,22,50]):
      10<19 -> take 10; 20<19? no -> take 19; 20<22 -> take 20; take remaining 22,50
      result: 10 -> 19 -> 20 -> 22 -> 50
  head2 = 10 -> 19 -> 20 -> 22 -> 50

  merge([5,7,8], [10,19,20,22,50]):
    5<10 -> take 5; 7<10 -> take 7; 8<10 -> take 8; take remaining 10,19,20,22,50
    result: 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 50
```

`flatten` returns the single sorted chain `5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 50` (linked via `bottom`).

---

## Complexity

- **Time:** `O(N * k)` worst case, where `N` is the total number of nodes and `k` is the number of columns. This recursion merges columns one at a time against "everything flattened so far" (a right-fold, not a balanced binary merge) — the last merge alone can touch nearly all `N` nodes, and summing that cost across all `k` merges gives `O(N*k)`. A balanced (pairwise, merge-sort-style) merge of the `k` columns would bring this down to the tighter `O(N log k)`.
- **Space:** `O(k)` recursion stack depth (one frame per column); nodes are re-linked in place.

---

## Pattern to Remember

```text
flatten(head):
  base case: head is null or only one column left
  disconnect head->next (keep head->bottom intact)
  recursively flatten the rest
  merge(head's own bottom-chain, the flattened rest)
```

### Key Idea

> **"Flatten a structure made of pre-sorted pieces" is a merge problem in disguise — recognizing that each column is already a sorted list turns the whole task into repeated applications of the same two-sorted-lists merge, just chained through recursion instead of needing any new sorting logic.**
