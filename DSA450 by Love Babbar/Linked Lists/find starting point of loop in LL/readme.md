# Find the Starting Point of a Loop in a Linked List

## Problem

Given a linked list that may contain a cycle, find the **1-indexed position** (from `head`) of the node where the cycle begins. Return `-1` if there's no cycle.

Examples:

```text
1 -> 2 -> 3 -> 4 -> 5 -> (back to 3)  → 3   (cycle starts at the 3rd node)
1 -> 2 -> 3 -> (back to 1)             → 1   (cycle starts at head)
1 -> 2                                  → -1  (no cycle)
```

---

## Intuition

**Floyd's cycle detection** in two phases:

1. **Find a meeting point**: a `slow` pointer (1 step) and a `fast` pointer (2 steps) are guaranteed to meet *somewhere* inside the cycle, if one exists — not necessarily at its start.
2. **Find the actual start**: a classic (and non-obvious without the proof) property of this algorithm — starting one pointer fresh from `head` and another from the phase-1 meeting point, then moving **both one step at a time**, makes them converge **exactly** at the cycle's starting node. (The underlying reason: the distance from `head` to the cycle start equals the distance from the meeting point back around to the cycle start, modulo the cycle length.)

---

## Approach

**`cycleStart(head)`:**

1. `findCycle(head)` — phase 1, returns a meeting point inside the cycle, or `nullptr` if there's no cycle.
2. If no meeting point, return `-1`.
3. Otherwise, `findNode(head, meetingPoint)` — phase 2 — already returns the correct **1-indexed** position of the cycle start, so return it directly.

**`findCycle(head)`:** standard slow/fast traversal; returns the first point `slow == fast`, or `nullptr` if either pointer runs off the end (no cycle).

**`findNode(head, meetingPoint)`:**

1. `ptr1 = head`, `ptr2 = meetingPoint`; advance both one step at a time until they meet — that meeting point is the cycle's start.
2. Count `ptr1`'s 1-indexed position from `head` (`cnt` starts at `1` for `head` itself, incrementing once per step taken).
3. Return `cnt`.

---

## Bug found and fixed

`cycleStart` previously returned `findNode(head, meetingPoint) + 1` — but `findNode` **already** returns the 1-indexed position (its internal `cnt` starts at `1` to represent `head` itself). Adding another `+1` double-counted, producing an answer one too high. Confirmed via testing:

- Cycle starting at the 3rd node: expected `3`, buggy version returned `4`.
- Cycle starting at `head` itself: expected `1`, buggy version returned `2`.

Fixed by removing the extra `+ 1`. Re-verified across 4 test cases (cycle at position 3, cycle at head, no cycle, cycle at position 2) — all now return the correct value.

---

## Code

```cpp
class Solution {
  public:
    int cycleStart(Node* head) {
        Node* meetingPoint = findCycle(head);
        if(!meetingPoint)
            return -1;
        
        // BUG FIX: findNode already returns the 1-indexed position of the cycle-start node (its
        // internal `cnt` starts at 1 for `head` itself) — adding another +1 here double-counts,
        // e.g. for a cycle starting at head it returned 2 instead of the correct 1. Confirmed via
        // testing: a cycle starting at the 3rd node returned 4 instead of 3 with the extra +1.
        return findNode(head, meetingPoint);
    }
    
    // Floyd's cycle detection, phase 1: slow (1 step) and fast (2 steps) are guaranteed to meet
    // SOMEWHERE inside the cycle if one exists — not necessarily at its start.
    Node* findCycle(Node* head) {
        Node* slow = head, *fast = head;
        while(slow && fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if(slow == fast)
                return slow;
        }
        return nullptr;
    }
    
    // Floyd's cycle detection, phase 2: a classic (if initially non-obvious) property of the
    // algorithm is that moving one pointer from `head` and another from the phase-1 meeting point,
    // both one step at a time, makes them converge EXACTLY at the cycle's starting node.
    int findNode(Node* head, Node* meetingPoint) {
        Node* ptr1 = head, *ptr2 = meetingPoint;
        while(ptr1 != ptr2) {
            ptr1 = ptr1->next;
            ptr2 = ptr2->next;
        }
        
        // ptr1 (== ptr2) now sits at the cycle's start; count its 1-indexed position from head
        Node* temp = head;
        int cnt = 1;
        while(temp != ptr1) {
            ++cnt;
            temp = temp->next;
        }
        
        return cnt;
    }
};
```

---

## Example

Consider `1 -> 2 -> 3 -> 4 -> 5 -> (back to 3)` (cycle start is the 3rd node):

```text
Phase 1 (findCycle): slow/fast eventually meet at some node inside the cycle (exact node depends
on cycle length and entry point, but Floyd's algorithm guarantees a meeting happens).

Phase 2 (findNode): ptr1=head(1), ptr2=meetingPoint
  advance both one step at a time until ptr1==ptr2 -> they converge at node 3 (the cycle start)

Count position: temp=head(1), cnt=1
  temp(1)!=ptr1(3) -> cnt=2, temp=2
  temp(2)!=ptr1(3) -> cnt=3, temp=3
  temp(3)==ptr1(3) -> stop

findNode returns cnt=3
```

`cycleStart` returns **3**.

---

## Complexity

- **Time:** `O(n)` — each phase is a bounded number of linear passes through the list.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
phase 1: slow/fast pointers meet somewhere in the cycle (standard cycle detection)
phase 2: one pointer from head, one from the meeting point, both step by step -> converge at cycle start
answer = 1-indexed position of that convergence point from head
```

### Key Idea

> **Floyd's algorithm's second phase is a near-magical property worth memorizing rather than re-deriving: resetting one pointer to the head and stepping both pointers in lockstep always meets at the cycle's entry — but it's easy to then fumble a simple indexing detail on top of an otherwise-correct algorithm, which is exactly what happened here.**
