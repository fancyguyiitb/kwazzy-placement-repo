# Split a Circular Linked List Into Two Halves

## Problem

Given a circular linked list, split it into two separate circular linked lists of (as close to) equal size. If the length is odd, the first half gets the extra node.

Examples:

```text
1 -> 2 -> 3 -> 4 -> (back to 1)
→ first half: 1 -> 2 -> (back to 1), second half: 3 -> 4 -> (back to 3)

1 -> 2 -> 3 -> 4 -> 5 -> (back to 1)
→ first half: 1 -> 2 -> 3 -> (back to 1), second half: 4 -> 5 -> (back to 4)
```

---

## Intuition

The classic **slow/fast pointer** technique finds the midpoint in one pass: `slow` advances one step at a time, `fast` advances two steps at a time, so by the time `fast` wraps back around to (or just before) `head`, `slow` sits at the last node of the first half. The loop's two stopping conditions handle both list-length parities:

- `fast->next != head` — stops `fast` from stepping *past* `head` in the **even**-length case (where `fast` lands exactly on the node just before `head`).
- `fast->next->next != head` — stops `fast`'s 2-step jump from landing exactly on `head` in the **odd**-length case.

Once `slow` is positioned correctly, the list splits into two pieces, and each piece just needs its own tail closed back around to its own head to become a valid circular list again.

---

## Approach

1. Find the midpoint: advance `slow` by 1 and `fast` by 2 each iteration, stopping via the two parity-handling conditions above.
2. `head2 = slow->next` — the first node of the second half.
3. `slow->next = head` — close the first half into its own circle (`head ... slow -> head`).
4. Walk `temp` from `head2` until `temp->next == head` (the last node of the original list, which still points at the original `head`) — this is the end of the second half.
5. `temp->next = head2` — close the second half into its own circle.
6. Return `{head, head2}`.

---

## Code

```cpp
class Solution {
  public:
    // NOTE: for a single-node circular list (head->next == head), the loop below never executes
    // (fast->next is already head), so slow stays at head and head2 ends up equal to head itself —
    // both halves returned are the same single node. "Splitting" a 1-node list into two halves
    // isn't really well-defined, so this degenerate case isn't specially handled here.
    pair<Node *, Node *> splitList(struct Node *head) {
        // Find the midpoint using slow/fast pointers. The two loop-stop conditions handle both
        // parities: `fast->next != head` catches the even-length case (fast reaches the node just
        // before wrapping), and `fast->next->next != head` catches the odd-length case (fast's
        // 2-step jump would land exactly on head) — together they stop slow at the last node of
        // what will become the first half, which gets the extra node when the list length is odd.
        Node *slow = head, *fast = head;
        while(slow && fast && fast->next != head && fast->next->next != head) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // head2 is the first node of the second half; close the first half into its own circle
        Node* head2 = slow->next;
        slow->next = head;

        // walk to the end of the second half (the node whose next still points at the original
        // head) and close it into its own circle too
        Node* temp = head2;
        while(temp->next != head) {
            temp = temp->next;
        }
        temp->next = head2;

        return {head, head2};
    }
};
```

---

## Example

Consider `1 -> 2 -> 3 -> 4 -> 5 -> (back to 1)` (odd length, `n=5`):

```text
slow=1, fast=1
iter1: fast->next=2!=1, fast->next->next=3!=1 -> continue; slow=2, fast=1->next->next=3
iter2: slow=2,fast=3: fast->next=4!=1, fast->next->next=5!=1 -> continue; slow=3, fast=3->next->next=5
iter3: slow=3,fast=5: fast->next=5->next=1==head -> stop

head2 = slow->next = node4
slow->next = head -> node3->next = node1   (first half: 1->2->3->1)

temp=node4: temp->next=5!=head -> temp=5; temp->next=5->next=1==head -> stop, temp=node5
temp->next = head2 -> node5->next = node4  (second half: 4->5->4)
```

`splitList` returns `{head=node1, head2=node4}` — first half `1->2->3->1` (3 nodes, gets the extra one since `n=5` is odd), second half `4->5->4` (2 nodes).

---

## Complexity

- **Time:** `O(n)` — slow/fast traversal to find the midpoint (`O(n/2)`), plus a walk to the end of the second half (`O(n/2)`).
- **Space:** `O(1)` extra — only pointers rewired, no new nodes.

---

## Pattern to Remember

```text
slow=fast=head
while fast->next != head and fast->next->next != head:
  slow = slow->next; fast = fast->next->next
head2 = slow->next
slow->next = head           // close first half
walk from head2 to the node whose next == head, then set its next = head2   // close second half
return (head, head2)
```

### Key Idea

> **The slow/fast pointer technique needs two separate stopping conditions to correctly handle both even and odd lengths in a circular list — a single condition would either overshoot on one parity or undershoot on the other, since there's no `nullptr` to naturally stop the fast pointer the way there is in a non-circular list.**
