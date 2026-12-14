# Delete Nodes Which Have a Greater Value on Their Right

## Problem

Given a linked list, delete every node that has a **strictly greater** value somewhere to its right. Equivalently, keep only the nodes that are `>=` every node after them.

Examples:

```text
12 -> 15 -> 10 -> 11 -> 5 -> 6 -> 2 -> 3 → 15 -> 11 -> 6 -> 3
```

---

## Intuition

Checking "is there something bigger to my right?" directly would require looking ahead from every node — awkward in a singly linked list, since there's no easy backward traversal. The trick: **reverse the list first**. Once reversed, "everything to the right in the original order" becomes "everything already visited in the reversed scan" — which is exactly what a running maximum, tracked left-to-right, captures in a single pass. A node survives if it's `>=` the running maximum (meaning nothing bigger came before it in the reversed scan, i.e. nothing bigger is to its right in the original list); otherwise it's deleted.

After processing, reverse the (now-shortened) list back to restore the original order.

---

## Approach

**`compute(head)`:**

1. Reverse the list.
2. `maxVal` = the first node's value (the running maximum seen so far in the reversed scan).
3. Walk `curr` forward: for each `curr->next`,
   - If `curr->next->data < maxVal`: this node has something bigger earlier in the reversed scan (i.e. to its right in the original order) — delete it (unlink and free).
   - Otherwise: this node survives and becomes the new running maximum; advance `curr`.
4. Reverse the list back to restore the original order.
5. Return the new head.

**`reverseList(head)`:** standard iterative in-place reversal.

---

## Code

```cpp
class Solution {
public:

    Node* reverseList(Node* head) {
        Node* prev = nullptr;
        Node* curr = head;

        while(curr != nullptr) {
            Node* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }

        return prev;
    }

    // Keep a node iff nothing to its RIGHT (in the original list) is strictly greater than it.
    // Reversing the list turns "everything to the right" into "everything already visited" — so a
    // single left-to-right scan over the reversed list, tracking the running maximum seen so far,
    // can decide each node's fate in one pass: anything smaller than that running max had something
    // bigger come before it (i.e. to its right in the ORIGINAL order), so it gets deleted.
    Node* compute(Node* head) {

        // Reverse the list
        head = reverseList(head);

        // Maximum value seen so far
        int maxVal = head->data;

        Node* curr = head;

        while(curr != nullptr && curr->next != nullptr) {

            if(curr->next->data < maxVal) {
                // this node has a strictly greater element earlier in the reversed scan (i.e. to
                // its right in the original list) — delete it
                Node* temp = curr->next;
                curr->next = temp->next;
                delete temp;
            }
            else {
                // this node is >= everything seen so far — it survives, and becomes the new
                // running maximum for whatever comes next in the scan
                curr = curr->next;
                maxVal = curr->data;
            }
        }

        // Reverse back to original order
        head = reverseList(head);

        return head;
    }
};
```

---

## Example

Consider `12 -> 15 -> 10 -> 11 -> 5 -> 6 -> 2 -> 3`:

```text
reversed: 3 -> 2 -> 6 -> 5 -> 11 -> 10 -> 15 -> 12
maxVal = 3, curr = 3

curr=3: next=2, 2<3 -> delete 2.                     list: 3->6->5->11->10->15->12
curr=3: next=6, 6<3? no -> curr=6, maxVal=6
curr=6: next=5, 5<6 -> delete 5.                     list: 3->6->11->10->15->12
curr=6: next=11, 11<6? no -> curr=11, maxVal=11
curr=11: next=10, 10<11 -> delete 10.                list: 3->6->11->15->12
curr=11: next=15, 15<11? no -> curr=15, maxVal=15
curr=15: next=12, 12<15 -> delete 12.                list: 3->6->11->15
curr=15: next=null -> loop ends

reverse back: 15 -> 11 -> 6 -> 3
```

`compute` returns **`15 -> 11 -> 6 -> 3`**.

---

## Complexity

- **Time:** `O(n)` — two reversals plus one scan, all linear.
- **Space:** `O(1)` extra — only pointers rewired, no new nodes.

---

## Pattern to Remember

```text
reverse(list)
maxVal = head.data; curr = head
while curr.next exists:
  if curr.next.data < maxVal: delete curr.next
  else: curr = curr.next; maxVal = curr.data
reverse(list) back
```

### Key Idea

> **"Is there something bigger to my right?" is awkward to check directly in a forward-only singly linked list — reversing first turns the problem into "is there something bigger before me?", which a simple running maximum answers in one linear pass.**
