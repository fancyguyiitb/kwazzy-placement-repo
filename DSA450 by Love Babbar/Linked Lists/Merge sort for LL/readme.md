# Merge Sort for a Linked List

## Problem

Sort a linked list in ascending order.

Examples:

```text
3 -> 1 -> 2 → 1 -> 2 -> 3
```

---

## Intuition

Same divide-and-conquer idea as [merge sort for arrays](../../Searching%20%26%20Sorting/Merge%20sort/readme.md): split in half, recursively sort each half, merge the two sorted halves back together. The only real difference for a linked list is *how* the midpoint is found — there's no random access (`arr[n/2]`), so the classic **slow/fast pointer** technique locates it in a single pass instead.

---

## Approach

**`mergeSort(head)`:**

1. Base case: `0` or `1` nodes — already sorted.
2. `findMiddle(head)` locates the split point.
3. `head1 = head`, `head2 = middle->next` — then `middle->next = nullptr` physically severs the list into two independent halves.
4. Recursively sort each half.
5. `merge` the two sorted halves back into one.

**`findMiddle(head)`:** `slow`/`fast` pointer scan — `slow` advances 1 step, `fast` advances 2, while `fast->next && fast->next->next`. This lands `slow` on the **last node of the first half** (not the mathematical midpoint for even-length lists), which gives a stable split: the first half gets the extra node whenever the list length is odd.

**`merge(head1, head2)`:** standard two-pointer merge of two already-sorted lists, using a dummy head + `tail` to build the result. Using `<=` (not `<`) when comparing ties keeps the merge **stable** — always preferring `head1`'s node when values are equal.

---

## Code

```cpp
class Solution {
  public:
    // Divide and conquer, same shape as merge sort for arrays: split in half via slow/fast pointers
    // (no random access in a linked list, so this is how "the middle" is found), recursively sort
    // each half, then merge the two now-sorted halves back together.
    Node* mergeSort(Node* head) {
        //singular list and empty lists are sorted
        if(!head || !head->next)
            return head;
            
        Node* middle = findMiddle(head);
        Node* head1 = head, *head2 = middle->next;
        middle->next = nullptr; // physically split the list into two independent halves
        
        Node* leftHalf = mergeSort(head1);
        Node* rightHalf = mergeSort(head2);
        
        return merge(leftHalf, rightHalf);
    }
    //middle should be similar to the way we find in arrays
    // slow lands on the LAST node of the first half (not the true middle for even lengths) —
    // this gives a stable split where the first half gets the extra node on odd-length inputs
    Node* findMiddle(Node* head) {
        Node* slow = head, *fast = head;
        while(slow && fast && fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        
        return slow;
    }
    
    // standard merge of two already-sorted lists; `<=` (not `<`) on ties keeps the merge STABLE,
    // always preferring p1 when values are equal
    Node* merge(Node* head1, Node* head2) {
        //if either list empty, return other one
        if(!head1)
            return head2;
        if(!head2)
            return head1;
            
        Node* p1 = head1, *p2 = head2;
        Node* dummy = new Node(-1);
        Node* tail = dummy;
        while(p1 && p2) {
            if(p1->data <= p2->data) {
                tail->next = p1;
                p1 = p1->next;
            }
            else {
                tail->next = p2;
                p2 = p2->next;
            }
            tail = tail->next;
        }
        
        tail->next = p1 ? p1 : p2;
        
        return dummy->next;
    }
};
```

---

## Example

Consider `3 -> 1 -> 2`:

```text
findMiddle(3->1->2): slow=fast=3
  fast->next=1, fast->next->next=2 -> continue: slow=1, fast=2
  fast->next=2->next=null -> stop
  middle = node1

split: head1 = 3->1 (node1->next set to null), head2 = 2

mergeSort(3->1):
  findMiddle(3->1): slow=fast=3; fast->next=1, fast->next->next=null -> stop; middle=node3
  split: head1'=3, head2'=1
  mergeSort(3)=3, mergeSort(1)=1
  merge(3,1): 3<=1? no -> take 1; then take 3 -> result: 1->3

mergeSort(2) = 2

merge(1->3, 2):
  1<=2? yes -> take 1
  3<=2? no -> take 2
  take remaining 3
  result: 1->2->3
```

`mergeSort(3->1->2)` returns **`1 -> 2 -> 3`**.

---

## Complexity

- **Time:** `O(n log n)` — same recurrence as array merge sort, `T(n) = 2T(n/2) + O(n)`.
- **Space:** `O(log n)` recursion stack; `O(1)` extra beyond that, since merging re-links existing nodes instead of allocating new ones (only the `dummy` node per merge call is new, and it's discarded).

---

## Pattern to Remember

```text
mergeSort(head):
  base case: 0 or 1 nodes
  middle = findMiddle(head)           // slow/fast pointers
  head2 = middle->next; middle->next = null   // physically split
  return merge(mergeSort(head), mergeSort(head2))

merge: two-pointer walk, dummy head + tail, <= for stability
```

### Key Idea

> **Merge sort adapts to linked lists almost unchanged — the only real adjustment is swapping array-index midpoint-finding for a slow/fast pointer scan, since merging is already naturally suited to linked lists (no shifting needed, just re-pointing `next` links).**
