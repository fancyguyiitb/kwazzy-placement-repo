# Find Duplicate in Array of N+1 Integers

## Problem

Given an array `nums` of `n+1` integers, where every value is in the range `[1, n]`, find the **one duplicated value** — there's guaranteed to be exactly one repeated number (though it may appear more than twice), and the array must not be modified, with `O(1)` extra space.

Examples:

```text
nums = [1, 3, 4, 2, 2] → 2
nums = [3, 1, 3, 4, 2] → 3
```

---

## Intuition

Because every value is confined to `[1, n]` and there are `n+1` slots, the array can be reinterpreted as an **implicit linked list**: treat each index `i` as a node, and its "next" pointer as `nums[i]` (the value stored there, itself always a valid index). Since there are `n+1` nodes but only `n` possible "next" targets (`1..n`), by the pigeonhole principle **at least two indices must point to the same next index** — which is exactly what creates a **cycle** in this implicit list. The value where the cycle begins is the duplicated number (every path into that node comes from either the true predecessor or from the duplicate elsewhere in the array, both landing on the same value).

This is solved without extra space using **Floyd's cycle detection algorithm** (tortoise and hare) — the exact same algorithm used to detect a cycle in a real linked list.

---

## Approach

**Phase 1 — find a meeting point inside the cycle:**

1. `slow` and `fast` both start at `nums[0]` (this becomes the first step, equivalent to starting both at index `0` and stepping once).
2. Loop: `slow` advances one step (`slow = nums[slow]`), `fast` advances two steps (`fast = nums[nums[fast]]`), until they land on the same value. Since a cycle exists (guaranteed by the argument above), `fast` (moving twice as fast) is guaranteed to eventually "lap" `slow` inside the cycle and they meet.

**Phase 2 — find the cycle's entry point (the duplicate):**

1. Reset `fast` back to `nums[0]` (the start), leaving `slow` at the meeting point from phase 1.
2. Advance both `slow` and `fast` one step at a time. By Floyd's algorithm's classic guarantee, the distance from the list's start to the cycle's entry equals the distance from the meeting point to the cycle's entry (measured going around the cycle) — so moving both pointers at the same speed from these two positions makes them arrive at the cycle's entry point **simultaneously**.
3. Once `slow == fast`, that shared value is the duplicated number.

---

## Code

```cpp
// Floyd's cycle detection (tortoise and hare), reused for duplicate-finding: treat `nums` as a
// linked list where the "next" pointer from index i is nums[i]. Since every value is in [1, n] and
// there are n+1 elements, at least one value must repeat — meaning at least two indices point to
// the same "next" index, which is exactly what creates a cycle in this implicit linked list. The
// duplicate value is the node where that cycle begins.
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow = nums[0];
        int fast = nums[0];

        // Phase 1: advance slow by 1 step and fast by 2 steps until they meet somewhere inside the
        // cycle (guaranteed to happen, same reasoning as classic cycle detection in a linked list)
        do {
            slow = nums[slow];
            fast = nums[nums[fast]];
        } while(slow != fast);

        //put fast back at the first place
        fast = nums[0];

        // Phase 2: move both pointers one step at a time from here; they meet exactly at the start
        // of the cycle, which is the duplicated value (the classic Floyd's algorithm guarantee: the
        // distance from the start to the cycle entry equals the distance from the meeting point to
        // the cycle entry, going around the cycle)
        while(fast != slow) {
            slow = nums[slow];
            fast = nums[fast];
        }

        return slow;
    }
};
```

---

## Example

Consider `nums = [1, 3, 4, 2, 2]` (`n = 4`, so indices `0..4`, values `1..4`; expected duplicate: `2`):

```text
Implicit linked list (edge i -> nums[i]):
  0 -> 1 -> 3 -> 2 -> 4 -> 2 -> 4 -> 2 -> ...   (cycle: 2 -> 4 -> 2)

Phase 1:
  slow=nums[0]=1, fast=nums[0]=1
  step: slow=nums[1]=3, fast=nums[nums[1]]=nums[3]=2      slow=3, fast=2, not equal
  step: slow=nums[3]=2, fast=nums[nums[2]]=nums[4]=2      slow=2, fast=2, EQUAL -> stop

Phase 2:
  fast reset to nums[0]=1, slow stays at 2
  fast=1 != slow=2 -> step: slow=nums[2]=4, fast=nums[1]=3      slow=4, fast=3, not equal
  step: slow=nums[4]=2, fast=nums[3]=2                          slow=2, fast=2, EQUAL -> stop
```

`findDuplicate` returns **2** — the duplicated value.

---

## Complexity

- **Time:** `O(n)` — both phases run in linear time (standard Floyd's cycle detection bound).
- **Space:** `O(1)` — only two pointer variables, no modification of `nums` and no extra data structure.

---

## Pattern to Remember

```text
slow = fast = nums[0]
do { slow = nums[slow]; fast = nums[nums[fast]]; } while (slow != fast)   // find a meeting point
fast = nums[0]
while (slow != fast) { slow = nums[slow]; fast = nums[fast]; }             // find the cycle entry
return slow   // the duplicate
```

### Key Idea

> **Reinterpreting an array's values as "next" pointers turns "find the duplicate without extra space" into "find where a cycle begins in a linked list" — a problem cycle detection already solves optimally, so no new algorithm is needed, just a change of perspective on what the array represents.**
