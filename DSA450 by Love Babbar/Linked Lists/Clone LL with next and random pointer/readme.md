# Clone a Linked List With Next and Random Pointers

## Problem

Given a linked list where each node has a `next` pointer and a `random` pointer (which can point to *any* node in the list, or be `null`), create a **deep copy** of it — a completely independent list with the same structure (same `next` chain, same `random` targets, but pointing to new nodes, not the originals).

Examples:

```text
A(data=1, random=C) -> B(data=2, random=null) -> C(data=3, random=A)
→ A'(1, random=C') -> B'(2, random=null) -> C'(3, random=A')
```

---

## Intuition

A brute-force approach uses a hashmap from original node → clone node, so that once all clones exist, `random` pointers can be wired up with an `O(1)` lookup. The optimal approach avoids that hashmap entirely with a clever trick: **interleave each clone directly after its original** (`A -> A' -> B -> B' -> C -> C'`). Once interleaved, "the clone of node X" is simply `X->next` — so `original->random->next` directly gives "the clone of original's random target," with no lookup structure needed at all.

---

## Approach

**Phase 1 — interleave clones:** walk the original list; for each node, create a clone with the same data, and splice it in immediately after the original (`original->next = clone`, `clone->next = whatever original's next used to be`).

**Phase 2 — wire up `random` pointers:** walk the *original* nodes (skipping over their clones via `temp = temp->next->next`). For each original with a non-null `random`, set its clone's `random` to `temp->random->next` — the clone of whatever the original's `random` points to.

**Phase 3 — un-interleave:** walk the combined list again, pulling each clone out into a separate result list (via a dummy head + `tail`), while simultaneously restoring each original's `next` back to the next *original* node (undoing the phase-1 splice, so the input list is left in its original state).

---

## Code

```cpp
class Solution {
  public:
    // O(1) extra space (beyond the clone nodes themselves) via interleaving — avoids the brute-force
    // hashmap approach (original node -> clone node) by instead placing each clone directly after
    // its original, which lets `original->random->next` serve as a free lookup for "the clone of
    // original's random target" in phase 2, with no hashmap needed.
    Node* cloneLinkedList(Node* head) {
        // brute: copy whole list using hashmap
        //optimal: insert nodes in between LL itself
        
        // Phase 1: interleave a clone after each original node: A->B->C becomes A->A'->B->B'->C->C'
        Node* temp = head;
        while(temp) {
            Node* copyNode = new Node(temp->data);
            Node* nextNode = temp->next;
            temp->next = copyNode;
            copyNode->next = nextNode;
            temp = nextNode;
        }
        
        //now connect the random pointers
        // for each original, its clone's random should point at the CLONE of its own random target.
        // Since clones are interleaved right after their originals, "clone of X" is just X->next —
        // so original->random->next gives exactly that, without any hashmap lookup.
        temp = head;
        
        while(temp) {
            //do note that temp's random can be null!
            if(temp->random)
                temp->next->random = temp->random->next;
            temp = temp->next->next;
        }
        
        //create the final list
        // Un-interleave: pull each clone out into its own list (tail), while simultaneously
        // restoring each original's `next` back to the next ORIGINAL node (undoing phase 1's splice)
        temp = head;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
        
        
        while(temp) {
            tail->next = temp->next; // attach the clone to the result list
            temp->next = temp->next->next; // restore original's next, skipping past its clone
            tail = tail->next;
            temp = temp->next; // temp->next was just updated above to the next ORIGINAL node
        }
        
        return dummy->next;
    }
};
```

---

## Example

Consider `A(1, random=C) -> B(2, random=null) -> C(3, random=A)`:

```text
Phase 1 (interleave):
  A -> A'(1) -> B -> B'(2) -> C -> C'(3) -> null

Phase 2 (wire randoms):
  temp=A: A.random=C -> A.next(A').random = A.random.next = C.next = C'   [A'.random = C']
  temp=B: B.random=null -> skip
  temp=C: C.random=A -> C.next(C').random = C.random.next = A.next = A'   [C'.random = A']

Phase 3 (un-interleave):
  temp=A: tail.next=A.next=A'; A.next=A'.next=B (restored); tail=A'; temp=A.next=B
  temp=B: tail(A').next=B.next=B'; B.next=B'.next=C (restored); tail=B'; temp=B.next=C
  temp=C: tail(B').next=C.next=C'; C.next=C'.next=null (restored); tail=C'; temp=C.next=null
```

Result: `A'(1, random=C') -> B'(2, random=null) -> C'(3, random=A')` — a fully independent deep copy, and the original list `A -> B -> C` is left intact and unmodified.

---

## Complexity

- **Time:** `O(n)` — three linear passes over the list.
- **Space:** `O(1)` extra, excluding the newly-allocated clone nodes themselves (no hashmap needed).

---

## Pattern to Remember

```text
phase 1: interleave a clone after each original (A->A'->B->B'->...)
phase 2: original.next.random = original.random.next   (clone's random = clone of original's random)
phase 3: un-interleave, pulling clones into a separate list while restoring originals' next pointers
```

### Key Idea

> **Interleaving the clones directly after their originals turns "look up the clone of any node" from an O(1)-amortized hashmap operation into a literal O(1) pointer dereference (`node->next`) — the structural placement itself becomes the lookup table.**
