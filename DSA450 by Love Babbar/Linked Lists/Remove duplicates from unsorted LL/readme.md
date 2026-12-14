# Remove Duplicates From an Unsorted Linked List

## Problem

Given an **unsorted** linked list, remove duplicate values so each distinct value appears only once, keeping the **first** occurrence of each and preserving overall order.

Examples:

```text
1 -> 2 -> 1 -> 3 -> 2 → 1 -> 2 -> 3
```

This is the unsorted counterpart to [Remove Duplicates From a Sorted Linked List](../Remove%20duplicates%20from%20sorted%20LL/readme.md) — same goal, but without sortedness guaranteeing duplicates are adjacent, so a hash set is needed to remember every value already seen.

---

## Intuition

Since the list isn't sorted, a duplicate of the current node's value could be **anywhere earlier** in the list, not necessarily right next to it. A hash set (`mp`) tracks which values have already been encountered: the first time a value is seen, it's kept; every subsequent occurrence is deleted.

---

## Approach

1. Guard: empty list or single node — nothing to remove, return as-is.
2. `curr = head`, `prev = nullptr`, `mp` = empty value-seen set.
3. While `curr` is non-null:
   - **Already seen** (`mp[curr->data]` is true): this is a duplicate — delete `curr` by unlinking it (`prev->next = curr->next`), then advance `curr = prev->next`. `prev` doesn't move, since it's already pointing at the last node that survived.
   - **First time seeing this value**: mark it seen (`mp[curr->data] = true`), then advance both `prev = curr` and `curr = curr->next`.
4. Return `head`.

---

## Code

```cpp
class Solution {
  public:
    // Since the list is NOT sorted, a duplicate of curr's value could be anywhere earlier in the
    // list, not necessarily adjacent — so unlike the sorted-list version, a hash set is needed to
    // remember every value seen so far. Only the FIRST occurrence of each value survives; every
    // later occurrence gets deleted.
    Node* removeDuplicates(Node* head) {
        // brute: nested loops
        // better: sort the array and redo prev ques
        // optimal: use hashing
        if(!head || !head->next)
            return head;
        unordered_map<int, bool> mp;
        
        Node* curr = head, *prev = nullptr;
        
        while(curr) {
            if(mp[curr->data]) {
                // already seen this value before — delete curr, prev stays where it is (it's
                // already pointing at the last surviving node)
                Node* toDel = curr;
                prev->next = toDel->next;
                toDel->next = nullptr;
                delete(toDel);
                curr = prev->next;
            }
            else {
                // first time seeing this value — keep it, record it, and advance both pointers
                mp[curr->data] = true;
                prev = curr;
                curr = curr->next;
            }
        }
        
        return head;
    }
};
```

---

## Example

Consider `1 -> 2 -> 1 -> 3 -> 2` (nodes `a(1), b(2), c(1), d(3), e(2)`):

```text
curr=a(1): not seen -> mp={1}; prev=a, curr=b
curr=b(2): not seen -> mp={1,2}; prev=b, curr=c
curr=c(1): seen! -> delete c; b->next=d; curr=d (prev stays b)
curr=d(3): not seen -> mp={1,2,3}; prev=d, curr=e
curr=e(2): seen! -> delete e; d->next=null; curr=null (prev stays d)
loop ends
```

Final list: `a(1) -> b(2) -> d(3)` — `1 -> 2 -> 3`.

---

## Complexity

- **Time:** `O(n)` — each node visited once, `O(1)` average hash set operations.
- **Space:** `O(n)` for the hash set in the worst case (all distinct values).

---

## Pattern to Remember

```text
mp = {}, prev = null, curr = head
while curr:
  if curr.data in mp: delete curr (unlink from prev); curr = prev.next
  else: mp.add(curr.data); prev = curr; curr = curr.next
```

### Key Idea

> **Without sortedness to guarantee duplicates are adjacent, a hash set is the direct substitute — it turns "has this value appeared anywhere before?" into an O(1) lookup, at the cost of O(n) extra space that the sorted version doesn't need.**
