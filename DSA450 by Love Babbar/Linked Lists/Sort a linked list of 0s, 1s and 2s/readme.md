# Sort a Linked List of 0s, 1s, and 2s

## Problem

Given a linked list where every node's value is `0`, `1`, or `2`, sort it in place (rearranging nodes, not just their values) so all `0`s come first, then all `1`s, then all `2`s.

Examples:

```text
1 -> 2 -> 0 -> 1  →  0 -> 1 -> 1 -> 2
```

---

## Intuition

Same idea as the [Dutch National Flag array sort](../../Arrays/Sort%200%2C%201%2C%202%20%28DNF%20algo%29/readme.md), adapted to a linked list: instead of swapping values in place, **split the original list into three separate chains** (one per value) by redirecting pointers as you walk it, then **re-link the three chains** end to end in order.

The clever part is using a **dummy head node** for each chain and tracking its current tail with a separate pointer. While a chain is still empty, its tail pointer still points at its own dummy node — so the very first node appended to that chain (`tail->next = curr`) writes directly into `xDummy.next`, which is exactly what's needed to make the dummy's `.next` become that chain's real head once something is added.

---

## Approach

1. Create three dummy nodes (`zeroDummy`, `oneDummy`, `twoDummy`) and tail pointers for each, initially pointing at their own dummy.
2. Walk the original list once: for each node, save its `next` pointer (since it's about to be reassigned), then append the node to whichever of the three chains matches its value (`tail->next = curr; tail = curr;`).
3. After the walk, `two->next = nullptr` — terminate the 2-chain (it may still hold a stale `next` pointer from before it was detached).
4. **Re-link the chains**: if the 1-chain is non-empty, connect `0-chain tail -> 1-chain head` and `1-chain tail -> 2-chain head`. If the 1-chain is empty, skip straight to `0-chain tail -> 2-chain head` (linking to an empty chain would attach nothing).
5. **Return the correct head**: prefer `zeroDummy.next` if non-empty, else `oneDummy.next`, else `twoDummy.next`. Note that step 4 may have just *written into* `zeroDummy.next` (if the 0-chain itself was empty, its tail pointer was still `&zeroDummy`) — that's intentional, and it's exactly what correctly propagates the true combined head forward even when the 0-chain has no real nodes.

---

## Code

```cpp
class Solution {
public:
    // Partition into 3 separate chains (one per value), then re-link them together. A subtle but
    // important property this relies on: while a chain is still empty, its "tail" pointer (zero/
    // one/two) still points at its own dummy node — so the very first append (`tail->next = curr`)
    // writes directly into `xDummy.next`, which is exactly what's needed to make that dummy node's
    // `.next` correctly become the chain's real head.
    Node* segregate(Node* head) {
        if (!head || !head->next)
            return head;

        Node zeroDummy(-1), oneDummy(-1), twoDummy(-1);
        Node *zero = &zeroDummy, *one = &oneDummy, *two = &twoDummy;

        for (Node* curr = head; curr; ) {
            Node* next = curr->next;

            if (curr->data == 0) {
                zero->next = curr;
                zero = curr;
            }
            else if (curr->data == 1) {
                one->next = curr;
                one = curr;
            }
            else {
                two->next = curr;
                two = curr;
            }

            curr = next;
        }

        two->next = nullptr; // terminate the 2-chain (it may still point at a stale old `next`)

        // Connect non-empty lists: we HAVE to connect 0 list with either 1, or 2, whichever exists.
        // (if the 1-chain is empty, skip straight to connecting 0 with 2, since linking to an empty
        // chain would just attach nothing)
        if(oneDummy.next) {
            zero->next = oneDummy.next; //connect 0 list with 1 list
            one->next = twoDummy.next; //connect 1 list with 2 list 
        }
        else
            zero->next = twoDummy.next; //connect 0 list with 2 list if 1 list is empty
        
        //return whichever list is not empty — note zeroDummy.next may have just been overwritten
        //above (if there were no actual 0-nodes, `zero` was still &zeroDummy, so `zero->next = ...`
        //wrote straight into zeroDummy.next), which is exactly what correctly propagates the real
        //combined head forward when the 0-chain itself was empty
        if(zeroDummy.next)
            return zeroDummy.next;
        
        else if(oneDummy.next)
            return oneDummy.next;
            
        return twoDummy.next;
    }
};
```

---

## Example

Consider `1 -> 2 -> 0 -> 1` (nodes n1(1), n2(2), n3(0), n4(1)):

```text
Walk the list:
  n1(1): append to 1-chain -> oneDummy.next=n1, one=n1
  n2(2): append to 2-chain -> twoDummy.next=n2, two=n2
  n3(0): append to 0-chain -> zeroDummy.next=n3, zero=n3
  n4(1): append to 1-chain -> n1.next=n4, one=n4

two->next = nullptr  -> n2.next = nullptr

Re-link (oneDummy.next=n1 is non-empty):
  zero->next = oneDummy.next  -> n3.next = n1   (0-chain tail -> 1-chain head)
  one->next = twoDummy.next   -> n4.next = n2   (1-chain tail -> 2-chain head)

Final chain: zeroDummy.next=n3(0) -> n1(1) -> n4(1) -> n2(2) -> null
```

`segregate` returns the list **`0 -> 1 -> 1 -> 2`**.

---

## Complexity

- **Time:** `O(n)` — one pass to partition, `O(1)` work to re-link.
- **Space:** `O(1)` extra — no new nodes allocated (besides the 3 small stack-allocated dummy nodes), only pointers rewired.

---

## Pattern to Remember

```text
3 dummy heads + tails, walk the list once, append each node to its matching chain
terminate the last (2) chain with nullptr
relink: 0-tail -> 1-head (if 1-chain non-empty) -> 2-head; else 0-tail -> 2-head directly
return whichever dummy's .next ends up non-empty, checked in order 0, 1, 2
```

### Key Idea

> **A dummy head node sidesteps the usual "is this the first node" special case when building a list incrementally — and when a chain might end up completely empty, keeping its tail pointer defaulted to the dummy itself (rather than null) means the first real append automatically wires the dummy's `.next` correctly, with no extra branching needed.**
