# Rotate a Doubly Linked List by N Nodes

## Problem

Given a doubly linked list and an integer `k`, rotate it **left** by `k` nodes — the first `k` nodes move to the end, and the `(k+1)`-th node becomes the new head.

Examples:

```text
1 <-> 2 <-> 3 <-> 4 <-> 5, k=2 → 3 <-> 4 <-> 5 <-> 1 <-> 2
10 <-> 20 <-> 30 <-> 40 <-> 50 <-> 60, k=4 → 50 <-> 60 <-> 10 <-> 20 <-> 30 <-> 40
```

---

## Intuition

The classic trick for rotating a linked list without touching every node's data: temporarily make the list **circular** (connect the tail back to the head), then pick a new entry point and a new exit point into that circle, breaking the links at exactly those two spots. Since it's a left rotation, the node originally at position `k` (0-indexed) becomes the new head — everything before it (positions `0..k-1`) ends up wrapping around to the end via the circular connection.

---

## Approach

1. Handle trivial cases: empty list, single node, or `k == 0` — no rotation needed.
2. Find the `tail` and the list's length `n` (walking forward from `head`).
3. `k %= n` — normalize `k` (rotating by a full length is a no-op); if that leaves `k == 0`, return `head` unchanged.
4. **Make the list circular**: `tail->next = head`, `head->prev = tail`.
5. **Find the new head**: walk `k` steps forward from the original `head` — this lands on the node that should become the new head (the first `k` nodes are being "rotated away" to the end).
6. **Find the new tail**: `newHead->prev` (the node immediately before the new head in the circular arrangement) — this is where the "old" portion of the list now ends.
7. **Break the circular links** at exactly this new seam: `newTail->next = nullptr`, `newHead->prev = nullptr`. The *other* seam (where the original tail now connects to the original head) stays intact, since that connection is now a legitimate internal link in the rotated list.
8. Return `newHead`.

---

## Bug found and fixed

The "find new head" loop advanced `n - k` steps forward from the original head, instead of `k` steps. For the classic example `1<->2<->3<->4<->5`, `k=2` (expected result `3<->4<->5<->1<->2`, so the new head should be node `3`, reached by 2 steps forward), the buggy version advanced `n-k=3` steps, landing on node `4` instead — producing the wrong rotation entirely (effectively a *right* rotation by `k`, not the intended *left* rotation). Fixed by changing the loop bound from `n - k` to `k`. Verified via compiling and running: both the classic example and a second test case (`k=4` on a 6-node list) now produce the correct rotated order, and a backward traversal from the new tail confirms the `prev` pointers are consistently relinked too.

---

## Code

```cpp
class Solution {
public:
    Node* rotateDLL(Node* head, int k) {

        if(head == nullptr || head->next == nullptr || k == 0)
            return head;

        // Find tail and length
        Node* tail = head;
        int n = 1;

        while(tail->next != nullptr) {
            tail = tail->next;
            n++;
        }

        k %= n;

        if(k == 0)
            return head;

        // Make DLL circular
        tail->next = head;
        head->prev = tail;

        // New head is the k-th node from old head: rotating LEFT by k moves the first k nodes to
        // the end, so whatever was originally at position k (0-indexed) becomes the new head.
        // BUG FIX: this previously advanced `n - k` steps instead of `k` steps, landing on the
        // wrong node — e.g. for the classic example 1<->2<->3<->4<->5, k=2 (expected result
        // 3<->4<->5<->1<->2, so newHead should be node 3), advancing n-k=3 steps from head lands on
        // node 4, not node 3.
        Node* newHead = head;

        for(int i = 0; i < k; i++) {
            newHead = newHead->next;
        }

        // New tail is node immediately before new head
        Node* newTail = newHead->prev;

        // Break circular links
        newTail->next = nullptr;
        newHead->prev = nullptr;

        return newHead;
    }
};
```

---

## Example

Consider `1 <-> 2 <-> 3 <-> 4 <-> 5`, `k = 2`:

```text
n=5, k%5=2 (unchanged)

make circular: node5->next=node1, node1->prev=node5

find new head: walk 2 steps forward from node1 -> node2 -> node3
  newHead = node3

newTail = newHead->prev = node2

break links: node2->next = nullptr; node3->prev = nullptr

resulting forward traversal from newHead=node3:
  3 -> 4 -> 5 -> (5->next=1, the circular link, now a real internal link) -> 1 -> 2 -> (2->next=null)
```

`rotateDLL` returns the list **`3 <-> 4 <-> 5 <-> 1 <-> 2`**.

---

## Complexity

- **Time:** `O(n)` — one pass to find the tail/length, one pass (up to `k` steps) to find the new head.
- **Space:** `O(1)` extra — only pointers are rewired, no new nodes.

---

## Pattern to Remember

```text
find tail, length n; k %= n
make circular: tail->next = head, head->prev = tail
newHead = head advanced k steps forward     (the node that should become the new head)
newTail = newHead->prev
break the seam: newTail->next = null, newHead->prev = null
return newHead
```

### Key Idea

> **Temporarily closing a linked list into a circle turns "rotate" into "pick a new entry/exit point and cut there" — the rotation direction (left vs. right) is entirely determined by which node is chosen as the new head, so getting that single step-count right (`k` vs. `n-k`) is the whole bug surface for this technique.**
