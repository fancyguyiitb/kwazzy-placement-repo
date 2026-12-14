# Check If a Linked List Is a Palindrome

## Problem

Given a singly linked list, determine whether the sequence of values it holds reads the same forwards and backwards.

Examples:

```text
1 -> 2 -> 2 -> 1 → true
1 -> 2 -> 3 -> 2 -> 1 → true
1 -> 2 -> 3 -> 4 → false
```

---

## Intuition

A brute-force approach would copy the list (or its values) and compare against the reverse — `O(n)` extra space. The optimized approach avoids that: find the **midpoint**, physically **reverse** the second half in place, then walk two pointers outward from the start of each half, comparing values. If they all match, it's a palindrome.

The slow/fast pointer scan is tuned to stop with `slow` at the node **before** the true middle — this makes `slow->next` the correct starting point of "the second half" to reverse, and it naturally handles both parities correctly: for an odd-length list, the true middle node ends up excluded from both halves, which is exactly right, since a palindrome's middle element never needs a pairing partner.

---

## Approach

1. **Guard**: an empty list is trivially a palindrome — return `true`.
2. **Find the midpoint** (one before it): `slow` advances 1 step, `fast` advances 2 steps, while `fast->next && fast->next->next`.
3. **Reverse the second half**: `revHead = reverse(slow->next)`.
4. **Compare**: `p1` starts at `head`, `p2` starts at `revHead`. While `p2` isn't exhausted, compare `p1->data` and `p2->data`; if they ever differ, return `false`. Advance both. (Only `p2` needs to be checked for termination — it covers the shorter or equal half, so comparisons stop exactly when they should, without `p1` ever needing to be checked separately.)
5. If the loop completes without a mismatch, return `true`.

**`reverse(head)`**: standard recursive singly-linked-list reversal.

---

## Code

```cpp
class Solution {
  public:
    bool isPalindrome(Node *head) {
        //  brute: compare this with reverse of it
        //optimal: reverse part after the mid, and then use 2 pointers

        // guard against an empty list: without this, `fast->next` below would dereference a null
        // `fast` and crash (an empty sequence is trivially a palindrome anyway)
        if(!head)
            return true;

        //find mid, but previous one
        // (loop stops with `slow` at the node BEFORE the true middle — this is what makes
        // `slow->next` the correct start of "the second half" to reverse and compare, for both
        // even- and odd-length lists: for odd length, the true middle node itself ends up excluded
        // from both halves, which is exactly right since a palindrome's middle element never needs
        // a pairing partner)
        Node* slow = head, *fast = head;
        
        while(fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        
        Node* revHead = reverse(slow->next);
        
        Node* p1 = head, *p2 = revHead;
        
        // only monitor the pointer on the second (reversed) list: it's always the shorter or equal
        // half, so stopping when p2 runs out is exactly enough comparisons, and p1 never needs to
        // advance past where p2 stops
        while(p2) {
            if(p1->data != p2->data) 
                return false;
                
            p1 = p1->next;
            p2 = p2->next;
        }
        
        return true;
    }
    
    Node* reverse(Node* head) {
        if(!head || !head->next) return head;

        Node* revHead = reverse(head->next);
        Node* front = head->next;
        front->next = head;
        head->next = nullptr;

        return revHead;
    }
};
```

---

## Example

Consider `1 -> 2 -> 3 -> 2 -> 1` (odd length, `n = 5`):

```text
slow=1,fast=1
iter1: fast->next=2, fast->next->next=3 -> continue; slow=2, fast=3
iter2: fast->next=3->next=2(4th node), fast->next->next=4th->next=1(5th) -> continue; slow=3, fast=5th(data1)
iter3: fast->next=5th->next=null -> stop

slow = 3rd node (data=3, the true middle)
revHead = reverse(slow->next) = reverse(4th(data2) -> 5th(data1))
        = 5th(data1) -> 4th(data2), revHead = 5th node

p1=head(data1), p2=revHead(data1): match -> p1=2nd(data2), p2=4th(data2)
p1(data2) vs p2(data2): match -> p1=3rd(data3, the original middle, untouched), p2=4th->next=null
p2 is null -> loop ends
```

`isPalindrome` returns **true** — the middle node (`3`) was correctly never compared against anything, since it doesn't need a pairing partner.

---

## Complexity

- **Time:** `O(n)` — `O(n/2)` to find the midpoint, `O(n/2)` to reverse the second half, `O(n/2)` to compare.
- **Space:** `O(1)` extra for the iterative parts; `O(n)` recursion stack for the recursive `reverse` (could be made iterative for true `O(1)` space).

---

## Pattern to Remember

```text
find the node before the midpoint (slow/fast pointers)
reverse everything after it
walk two pointers from both starts, comparing, until the (shorter) reversed half is exhausted
```

### Key Idea

> **Reversing the second half in place avoids the "obvious" `O(n)` extra space of copying the list into an array — and finding the node just *before* the midpoint (rather than the midpoint itself) is what correctly excludes an odd list's single middle element from needing a comparison partner.**
