# Remove Loop in a Linked List

## Problem

Given a linked list that may contain a cycle, **break the cycle** (if one exists) so the list becomes a normal, finite, `nullptr`-terminated list again. Modifies the list in place; returns nothing.

Examples:

```text
1 -> 2 -> 3 -> 4 -> 5 -> (back to 3) → 1 -> 2 -> 3 -> 4 -> 5 -> nullptr
```

This builds directly on [Find the Starting Point of a Loop](../find%20starting%20point%20of%20loop%20in%20LL/readme.md) — same two-phase Floyd's detection, with one extra step: find the cycle's *last* node too, and set its `next` to `nullptr`.

---

## Intuition

Once the cycle's **starting** node is known (via the same two-phase Floyd's algorithm used to just *find* a loop's start), breaking the cycle just requires finding the node **immediately before** that starting node within the cycle — the cycle's last node — and redirecting its `next` pointer to `nullptr` instead of back to the start.

---

## Approach

1. `detectCycle(head)` — Floyd's phase 1: find a meeting point inside the cycle (or `nullptr` if there's no cycle, in which case there's nothing to do).
2. `findStartingNode(head, meetPoint)` — Floyd's phase 2: advance one pointer from `head` and another from `meetPoint`, one step at a time, until they converge — that's the cycle's start.
3. **Find the cycle's last node**: starting from `startingNode`, walk forward until finding the node whose `next` points *back* to `startingNode`. This correctly handles the edge case where the **entire list** is one big cycle (`startingNode == head`): the walk simply goes all the way around once, landing on the list's actual last node.
4. **Break the cycle**: set that last node's `next` to `nullptr`.

---

## Code

```cpp
class Solution {
  public:
    void removeLoop(Node* head) {
        //find loop in the LL
        Node* meetPoint = detectCycle(head);
        //if no cycle, nothing to reove, return
        if(!meetPoint)
            return;

        Node* startingNode = findStartingNode(head, meetPoint);

        // walk forward from the cycle's start until finding the node whose `next` points BACK to
        // the start — that's the last node of the cycle. This correctly handles the edge case where
        // the whole list is one big cycle (startingNode == head): the walk just goes all the way
        // around once, landing on the list's actual last node.
        Node* ptr = startingNode;
        while(ptr->next != startingNode)
            ptr = ptr->next;

        // cut the cycle by making the last node point to nothing, instead of back to the start
        ptr->next = nullptr;
    }
    
    // Floyd's cycle detection, phase 1: slow/fast meet somewhere inside the cycle (not necessarily
    // at its start) if one exists.
    Node* detectCycle(Node* head) {
        Node* slow = head, *fast = head;
        
        while(slow && fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            
            if(slow == fast)
                return slow;
        }
        
        return nullptr;
    }
    
    // Floyd's cycle detection, phase 2: a pointer from head and a pointer from the phase-1 meeting
    // point, advanced one step at a time, converge exactly at the cycle's starting node.
    Node* findStartingNode(Node* head, Node* meetPoint) {
        Node* slow = head, *fast = meetPoint;
        
        while(slow !=  fast) {
            slow = slow->next;
            fast = fast->next;
        }
        
        return slow;
    }
};
```

---

## Example

Consider `1 -> 2 -> 3 -> (back to 1)` (the whole list is the cycle, `startingNode == head`):

```text
detectCycle finds some meeting point inside the cycle (Floyd's phase 1)
findStartingNode converges both pointers at node 1 (startingNode = head)

ptr = startingNode = node1
  ptr->next = node2 != node1 -> ptr = node2
  ptr->next = node3 != node1 -> ptr = node3
  ptr->next = node1 == startingNode -> stop

ptr (node3) ->next = nullptr
```

Final list: `1 -> 2 -> 3 -> nullptr` — no longer circular.

Now consider `1 -> 2 -> 3 -> 4 -> 5 -> (back to 3)` (cycle starts partway through, with a "tail" `1, 2` before it):

```text
startingNode = node3 (found via the same two-phase process)

ptr = node3
  ptr->next = node4 != node3 -> ptr = node4
  ptr->next = node5 != node3 -> ptr = node5
  ptr->next = node3 == startingNode -> stop

ptr (node5) ->next = nullptr
```

Final list: `1 -> 2 -> 3 -> 4 -> 5 -> nullptr`.

---

## Complexity

- **Time:** `O(n)` — Floyd's two phases plus one more walk around the cycle, all linear.
- **Space:** `O(1)` extra.

---

## Pattern to Remember

```text
meetPoint = detectCycle(head)          // Floyd's phase 1
if no meetPoint: return                // no cycle, nothing to do
startingNode = findStartingNode(...)   // Floyd's phase 2
walk from startingNode until ptr->next == startingNode   // find the cycle's LAST node
ptr->next = nullptr                     // cut the cycle
```

### Key Idea

> **Once you know where a cycle starts, finding where it ends is just one more walk around the loop — and that walk works correctly even in the degenerate case where the "start" is the head itself, since there's no special-casing needed: the loop naturally terminates back at the start regardless of where that start happens to be.**
