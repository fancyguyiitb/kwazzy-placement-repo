# 3 Sum in a Sorted Doubly Linked List

## Problem

Given a **sorted** doubly linked list and a target value `x`, count the number of triplets of nodes whose values sum to `x`.

Examples:

```text
list = 1 <-> 2 <-> 4 <-> 5 <-> 6 <-> 8 <-> 9, x = 17 → 2   ((2,6,9) and (4,5,8))
```

---

## Intuition

This extends [Three Sum](../../Arrays/Three%20Sum/readme.md)'s "fix one element, two-pointer the rest" strategy to a doubly linked list. Since the list is already sorted, no array/extra sorting is needed — the **forward (`next`) and backward (`prev`) pointers of a doubly linked list directly give the two-pointer sweep for free**, with `first` walking forward from just after the fixed node and `second` walking backward from the list's tail.

For each node `current`, fix it as the smallest element of the triplet, then count pairs in the rest of the list (from `current->next` to the list's tail) that sum to `x - current->data`.

---

## Approach

**`countTriplets(head, x)`:**

1. Find `last`, the tail of the list (walk forward until `next == NULL`).
2. For each `current` node in the list: let `first = current->next`, and count how many pairs within `[first, last]` sum to `x - current->data`, via `countPairs`. Add that count to the running total.
3. Return the total.

**`countPairs(first, last, value)`:** a standard sorted two-pointer pair-count, using `next`/`prev` instead of array indices.

1. `second = last`.
2. While `first` and `second` are both valid, distinct, and haven't crossed (`second->next != first`):
   - If `first->data + second->data == value`: a pair found — increment `count`, advance `first` forward and `second` backward (both move, since we need a *different* pair next, not a repeat).
   - If the sum is too big: move `second` backward (`second->prev`) to shrink it.
   - If the sum is too small: move `first` forward (`first->next`) to grow it.
3. Return `count`.

---

## Bugs found and fixed

This file had multiple severe compile-blocking bugs:

1. **Duplicate function name**: the pair-counting helper was named `countTriplets` — identical to the actual triplet-counting function below it. Since `Node*` and `struct Node*` are the exact same type in C++ (`struct` here is just an elaborated-type-specifier, not a distinct overload), this was a straight redefinition error.
2. **Signature mismatch**: the helper was declared `(Node* head, int value)` — 2 parameters — but called as `countPairs(first, last, x - current->data)`, 3 arguments, under a completely different name.
3. **Undeclared variables**: the helper's body referenced `first` and `second` pointers that were never declared or initialized anywhere within it.

Fixed by renaming the helper to `countPairs` and giving it the `(first, last, value)` signature the call site actually expects, with `second` initialized from the `last` parameter inside the function body. Verified correct by hand-tracing the classic example above, which correctly finds 2 triplets.

---

## Code

```cpp
// function to count pairs whose sum equal to given 'value', searching within the doubly linked
// list range [first, last] (inclusive)
int countPairs(Node* first, Node* last, int value) {
    int count = 0;
    Node* second = last;

    // The loop terminates when either of two pointers
    // become NULL, or they cross each other (second->next
    // == first), or they become same (first == second)
    while (first != NULL && second != NULL &&
           first != second && second->next != first) {

        // pair found
        if ((first->data + second->data) == value) {

            // increment count
            count++;

            // move first in forward direction
            first = first->next;

            // move second in backward direction
            second = second->prev;
        }

        // if sum is greater than 'value'
        // move second in backward direction
        else if ((first->data + second->data) > value)
            second = second->prev;

        // else move first in forward direction
        else
            first = first->next;
    }

    // required count of pairs
    return count;
}

// function to count triplets in a sorted doubly linked list
// whose sum is equal to a given value 'x'
int countTriplets(struct Node* head, int x)
{
    // if list is empty
    if (head == NULL)
        return 0;

    struct Node* current, *first, *last;
    int count = 0;

    // get pointer to the last node of
    // the doubly linked list
    last = head;
    while (last->next != NULL)
        last = last->next;

    // traversing the doubly linked list
    for (current = head; current != NULL; current = current->next) {

        // for each current node
        first = current->next;

        // count pairs with sum(x - current->data) in the range
        // first to last and add it to the 'count' of triplets
        count += countPairs(first, last, x - current->data);
    }

    // required count of triplets
    return count;
}
```

---

## Example

Consider `list = 1 <-> 2 <-> 4 <-> 5 <-> 6 <-> 8 <-> 9`, `x = 17`:

```text
current=1: countPairs(first=2, last=9, value=16)
  2+9=11<16 -> first=4; 4+9=13<16 -> first=5; 5+9=14<16 -> first=6; 6+9=15<16 -> first=8
  first=8,second=9: 17!=16, 17>16 -> second=8 (prev of 9) -> first==second -> stop
  returns 0

current=2: countPairs(first=4, last=9, value=15)
  4+9=13<15 -> first=5; 5+9=14<15 -> first=6
  first=6,second=9: 6+9=15==15 -> count=1; first=8, second=8 -> first==second -> stop
  returns 1   (pair {6,9} -> triplet {2,6,9})

current=4: countPairs(first=5, last=9, value=13)
  5+9=14>13 -> second=8
  first=5,second=8: 5+8=13==13 -> count=1; first=6, second=6 -> first==second -> stop
  returns 1   (pair {5,8} -> triplet {4,5,8})

current=5: countPairs(first=6, last=9, value=12)
  6+9=15>12 -> second=8; 6+8=14>12 -> second=6 -> first==second -> stop
  returns 0

current=6,8,9: all return 0 (too few remaining nodes, or no match)

total = 0+1+1+0+0+0+0 = 2
```

`countTriplets` returns **2** — the triplets `(2,6,9)` and `(4,5,8)`.

---

## Complexity

- **Time:** `O(n^2)` — `O(n)` outer loop over `current`, each with an `O(n)` two-pointer sweep.
- **Space:** `O(1)` extra — no extra data structures, just pointer walking.

---

## Pattern to Remember

```text
last = tail of the sorted list
for current in list:
  first = current->next
  count += countPairs(first, last, x - current->data)

countPairs(first, last, value):
  second = last
  while first, second valid, distinct, not crossed:
    sum == value: count++; first = first->next; second = second->prev
    sum >  value: second = second->prev
    sum <  value: first = first->next
```

### Key Idea

> **A sorted doubly linked list gives the two-pointer technique "for free" — the `next`/`prev` links directly provide forward and backward traversal without needing array indices, so the same 3Sum logic transfers over almost unchanged, just walking pointers instead of incrementing/decrementing indices.**
