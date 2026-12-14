# Delete a Node From a Circular Linked List (by Key)

## Problem

Given a **circular** singly linked list and a value `key`, delete the first node with that value (found by walking forward from the head) and return the (possibly new) head.

Examples:

```text
1 -> 2 -> 3 -> (back to 1), delete key=1 → 2 -> 3 -> (back to 2)
```

---

## Intuition

Three cases, depending on where the matching node is:

1. **The head itself** needs deleting — since circular lists have no "previous" pointer readily available and no `nullptr` to stop at, finding the node *before* the head requires an explicit scan all the way around (`last`, the node whose `next` is `head`).
2. **Some other (non-head) node** needs deleting — a standard scan with a trailing `prev` pointer finds it, and removal is a simple unlink.
3. **`key` isn't present anywhere** — the scan wraps all the way back to `head` without finding a match.

---

## Approach

1. **Guard**: empty list → `nullptr`.
2. **Search loop**: walk `curr` forward from `head->next` (with `prev` trailing one behind), stopping either when `curr` wraps back around to `head`, or when a node with `data == key` is found.
3. **Head deletion** (`head->data == key`):
   - Single-node list (`head->next == head`): delete it, return `nullptr`.
   - Otherwise: find `last` (the node whose `next` is `head`, i.e. the node right before it in the circle). Remember the original head node, reassign `head` to `head->next` (the new head), relink `last->next = head` to keep the circle intact, then delete the **remembered original head node** — not whatever the earlier search loop happened to land on (see bug below).
4. **Key not found** (`curr == head` after the search loop, and `head->data != key`): return `head` unchanged.
5. **Any other node**: standard unlink — `prev->next = curr->next`, delete `curr`.

---

## Bug found and fixed

In the head-deletion branch, the original code did `delete curr` — but `curr` comes from the **unrelated** search loop above, which was looking for the *first* node matching `key` starting from `head->next`. If the list contains a **duplicate** value elsewhere (e.g. the head has value `1`, and some other node later in the list *also* has value `1`), that search loop stops early at the duplicate instead of wrapping all the way back to `head`. So `curr` ends up pointing at the wrong node (the duplicate, not the actual head) — and deleting that wrong node, without first unlinking it from its neighbors, leaves a **dangling pointer** in the list (some other node's `next` still points at freed memory), while the real head node that should have been removed is never freed at all.

Confirmed via testing: a circular list `A(1) -> B(2) -> C(1) -> A`, deleting `key=1`, **segfaulted** with the original code. Fixed by explicitly saving a reference to the real head (`oldHead = head`) before reassigning `head`, and deleting `oldHead` instead of `curr`. Verified against 5 test cases after the fix (duplicate-key head delete, single node, head delete with no duplicates, middle-node delete, key-not-found) — all pass, including the previously-crashing case.

---

## Code

```cpp
class Solution {
public:
    Node* deleteNode(Node* head, int key) {
        // If the list is empty
        if(!head)
            return nullptr;

        //find node and its previous node
        Node* prev = head;
        Node* curr = head->next;

        while(curr != head && curr->data != key) {
            prev = curr;
            curr = curr->next;
        }

        //if head itself is to be deleted
        if(head->data == key) {
            //if single node is present
            if(head->next == head) {
                delete head;
                return nullptr;
            }

            //find last node
            Node* last = head;
            while(last->next != head) {
                last = last->next;
            }

            // BUG FIX: must remember and delete the ORIGINAL head node specifically — not `curr`.
            // `curr` comes from the unrelated search loop above, which was looking for the first
            // node matching `key` starting from head->next; if the list contains a DUPLICATE value
            // elsewhere (e.g. head=1, and some other node later in the list also has data=1), that
            // loop stops early at the duplicate instead of wrapping back to head, so `curr` ends up
            // pointing at the wrong node. Deleting that wrong node (without unlinking it from its
            // neighbors first) leaves a dangling pointer in the list, while the real head node is
            // never freed. Confirmed via testing: a circular list A(1)->B(2)->C(1)->A, deleting
            // key=1, segfaults with the old code (which does `delete curr`).
            Node* oldHead = head;

            head = head->next;
            last->next = head;

            delete oldHead;
            return head;
        }

        //if node to be deleted is not found
        if(curr == head) {
            return head;
        }

        //deleting any other node
        prev->next = curr->next;
        delete curr;

        return head;
    }
};
```

---

## Example

Consider the circular list `A(1) -> B(2) -> C(1) -> A` (duplicate value `1`), deleting `key = 1`:

```text
search loop: curr starts at B(2). B!=head && B.data(2)!=1 -> advance: prev=B, curr=C
             C!=head && C.data(1)!=1? false (1==1) -> loop stops here, curr=C (the duplicate, NOT A)

head->data(1)==key(1) -> enter head-deletion branch
  head->next(B) == head(A)? no -> not single-node
  find last: walk from A until last->next==A -> last=C

  oldHead = A (the node we actually need to delete)
  head = head->next = B
  last->next = head -> C->next = B

  delete oldHead (deletes A, correctly) -- NOT delete curr (which would have deleted C, the wrong node)
  return head (B)
```

Resulting list: `B(2) -> C(1) -> B` — correctly removes `A`, with `C` (same value, different node) still intact and properly linked.

---

## Complexity

- **Time:** `O(n)` — the search loop and the "find last" loop are each a single pass around the list.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
if head itself matches:
  single node: delete and return nullptr
  else: find `last` (node before head), save the REAL node to delete before reassigning head,
        reassign head, relink last->next=head, delete the SAVED node
else: standard prev/curr scan and unlink
```

### Key Idea

> **When a variable from one part of an algorithm (here, a search loop's `curr`) gets reused later for an unrelated purpose (identifying "the node to delete"), always double-check they're actually guaranteed to refer to the same thing — duplicate values are exactly the kind of input that breaks an assumption like "the search loop will land back on `head`," and the fix is simply to track the actually-needed reference explicitly instead of relying on incidental loop state.**
